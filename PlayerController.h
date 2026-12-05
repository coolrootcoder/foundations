#pragma once

#include <Foundation.h> // match the path the engine uses

class PlayerController final : public Foundation::Script {
public:
  void OnCreate() override;
  void OnUpdate(float deltaTime) override;
  void OnDestroy() override;
};