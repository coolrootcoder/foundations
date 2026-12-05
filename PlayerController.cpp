#include "PlayerController.h"
#include <Foundation.h>
void PlayerController::OnCreate() {
  if (HasActor()) {
    SetPosition({0.0f, 2.0f, 0.0f});
    // Optional:
    // SetColor({0.2f, 0.6f, 1.0f});
    // SetVisible(true);
  }
}

void PlayerController::OnUpdate(float deltaTime) {
  // Input will go here once the Input API is connected.
  // Example skeleton:
  // Translate({0.0f, 0.0f, 3.0f * deltaTime});

  (void)deltaTime;
}

void PlayerController::OnDestroy() {}