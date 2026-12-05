#pragma once

// Foundation public gameplay API.
// Include with: #include <foundation/Foundation.h>
#include <glm/glm.hpp>
#include <string>

namespace Foundation {
using Vector2 = glm::vec2;
using Vector3 = glm::vec3;
using Vector4 = glm::vec4;

class Actor {
public:
    virtual ~Actor() = default;
    virtual const std::string& GetName() const = 0;
    virtual Vector3 GetPosition() const = 0;
    virtual void SetPosition(const Vector3& value) = 0;
    virtual Vector3 GetRotation() const = 0;
    virtual void SetRotation(const Vector3& value) = 0;
    virtual Vector3 GetScale() const = 0;
    virtual void SetScale(const Vector3& value) = 0;
    virtual Vector3 GetVelocity() const = 0;
    virtual void SetVelocity(const Vector3& value) = 0;
    virtual void AddForce(const Vector3& force) = 0;
    virtual void Translate(const Vector3& offset) = 0;
    virtual void Rotate(const Vector3& degrees) = 0;
    virtual void SetVisible(bool visible) = 0;
    virtual bool IsVisible() const = 0;
    virtual Vector3 GetColor() const = 0;
    virtual void SetColor(const Vector3& color) = 0;
    virtual float GetMetallic() const = 0;
    virtual void SetMetallic(float value) = 0;
    virtual float GetRoughness() const = 0;
    virtual void SetRoughness(float value) = 0;
};

class Script {
public:
    virtual ~Script() = default;
    virtual void OnCreate() {}
    virtual void OnUpdate(float deltaTime) { (void)deltaTime; }
    virtual void OnDestroy() {}
    Actor* GetActor() const noexcept { return actor_; }

    // Engine-side binding point. Scripts should not call this themselves.
    void BindActor(Actor* actor) noexcept { actor_ = actor; }
private:
    Actor* actor_ = nullptr;
};

namespace Math {
inline constexpr float Pi = 3.14159265358979323846f;
inline float Degrees(float radians) { return glm::degrees(radians); }
inline float Radians(float degrees) { return glm::radians(degrees); }
}
} // namespace Foundation
