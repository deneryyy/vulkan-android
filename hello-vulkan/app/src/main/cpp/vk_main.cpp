/*
 * Copyright (C) 2022 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <android/asset_manager_jni.h>
#include <android/native_window_jni.h>
#include <game-activity/native_app_glue/android_native_app_glue.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include <iostream>

#include "hellovk.h"

/*
 * Shared state for the app. This will be accessed within lifecycle callbacks
 * such as APP_CMD_START or APP_CMD_INIT_WINDOW.
 *
 * We store:
 * struct android_app - a pointer to the Android application handle
 *
 * vkt::HelloVK - a pointer to our (this) Vulkan application in order to call
 *  the rendering logic
 *
 * bool canRender - a flag which signals that we are ready to call the vulkan
 * rendering logic
 *
 */
struct VulkanEngine {
  struct android_app* app;
  vkt::HelloVK* app_backend;
  bool canRender = false;
};

/**
 * Called by the Android runtime whenever events happen so the
 * app can react to it.
 */
static void HandleCmd(struct android_app* app, int32_t cmd) {
  auto* engine = (VulkanEngine*)app->userData;
  switch (cmd) {
    case APP_CMD_START:
      if (engine->app->window != nullptr) {
        engine->app_backend->reset(app->window, app->activity->assetManager);
        engine->app_backend->initVulkan();
        engine->canRender = true;
      }
    case APP_CMD_INIT_WINDOW:
      // The window is being shown, get it ready.
      LOGI("Called - APP_CMD_INIT_WINDOW");
      if (engine->app->window != nullptr) {
        LOGI("Setting a new surface");
        engine->app_backend->reset(app->window, app->activity->assetManager);
        if (!engine->app_backend->initialized) {
          LOGI("Starting application");
          engine->app_backend->initVulkan();
        }
        engine->canRender = true;
      }
      break;
    case APP_CMD_TERM_WINDOW:
      // The window is being hidden or closed, clean it up.
      engine->canRender = false;
      break;
    case APP_CMD_DESTROY:
      // The window is being hidden or closed, clean it up.
      LOGI("Destroying");
      engine->app_backend->cleanup();
    default:
      break;
  }
}

/*
 * Key events filter to GameActivity's android_native_app_glue. This sample does
 * not use/process any input events, return false for all input events so system
 * can still process them.
 */
extern "C" bool VulkanKeyEventFilter(const GameActivityKeyEvent*) {
  return false;
}
extern "C" bool VulkanMotionEventFilter(const GameActivityMotionEvent*) {
  return false;
}

/*
 * Process user touch and key events. GameActivity double buffers those events,
 * applications can process at any time. All of the buffered events have been
 * reported "handled" to OS. For details, refer to:
 * d.android.com/games/agdk/game-activity/get-started#handle-events
 */
static void HandleInputEvents(/*vkt::Camera* camera, */struct android_app* app) {
  auto inputBuffer = android_app_swap_input_buffers(app);
  if (inputBuffer == nullptr) {
    return;
  }

  /*
  if (inputBuffer->motionEventsCount) {
    for (uint64_t i = 0; i < inputBuffer->motionEventsCount; ++i) {
      GameActivityMotionEvent* motionEvent = &inputBuffer->motionEvents[i];

      if (motionEvent->pointerCount > 0) {
        const int action = motionEvent->action;
        const int actionMasked = action & AMOTION_EVENT_ACTION_MASK;

        uint32_t pointerIndex = GAMEACTIVITY_MAX_NUM_POINTERS_IN_MOTION_EVENT;
        struct CookedEvent ev;
        memset(&ev, 0, sizeof(ev));
        ev.motionIsOnScreen = motionEvent->source == AINPUT_SOURCE_TOUCHSCREEN;
        if (ev.motionIsOnScreen) {
          ev.motionMinX = 0.0f;
          ev.motionMaxX = SceneManager::GetInstance()->GetScreenWidth();
          ev.motionMinY = 0.0f;
          ev.motionMaxY = SceneManager::GetInstance()->GetScreenHeight();
        }

        switch (actionMasked) {
          case AMOTION_EVENT_ACTION_MOVE: {
            ev.type = COOKED_EVENT_TYPE_POINTER_MOVE;
            for (uint32_t i = 0; i < motionEvent->pointerCount; ++i) {
              auto pointer = motionEvent->pointers[i];
              camera->processMouseMovement(pointer->rawX, pointer->rawY);
              _cookEventForPointerIndex(motionEvent, callback, ev, i);
            }
            break;
          }
          default:
            break;
        }
      }
    }
  }
*/
  // For the minimum, apps need to process the exit event (for example,
  // listening to AKEYCODE_BACK). This sample has done that in the Kotlin side
  // and not processing other input events, we just reset the event counter
  // inside the android_input_buffer to keep app glue code in a working state.
  android_app_clear_motion_events(inputBuffer);
  android_app_clear_motion_events(inputBuffer);
}

/*
 * Entry point required by the Android Glue library.
 * This can also be achieved more verbosely by manually declaring JNI
 * functions and calling them from the Android application layer.
 */
void android_main(struct android_app* state) {
  VulkanEngine engine{};
  vkt::HelloVK vulkanBackend{};
  vkt::MiniCam camera = vkt::MiniCam();
  vulkanBackend.camera = &camera;

  engine.app = state;
  engine.app_backend = &vulkanBackend;
  state->userData = &engine;
  state->onAppCmd = HandleCmd;

  android_app_set_key_event_filter(state, VulkanKeyEventFilter);
  android_app_set_motion_event_filter(state, VulkanMotionEventFilter);

  while (!state->destroyRequested) {
    android_poll_source* source;
    auto result = ALooper_pollOnce(engine.canRender ? 0 : -1, nullptr, nullptr,
                                   (void**)&source);
    if (result == ALOOPER_POLL_ERROR) {
      LOGE("ALooper_pollOnce returned an error");
      std::abort();
    }

    if (source != nullptr) {
      source->process(state, source);
    }

    HandleInputEvents(state);

    if (engine.canRender) {
      engine.app_backend->render();
    }
  }
}
