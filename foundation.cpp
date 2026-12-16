#define GLM_ENABLE_EXPERIMENTAL
#define STB_IMAGE_IMPLEMENTATION

#include <SDL3/SDL.h>
#include <SDL3/SDL_audio.h>
#include <SDL3/SDL_keyboard.h>
#include <glad/gl.h>
#include <imgui.h>
#include <imgui_internal.h>
#include <backends/imgui_impl_sdl3.h>
#include <backends/imgui_impl_opengl3.h>
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/quaternion.hpp>
#include <filesystem>
#include <string>
#include <vector>
#include <cstdint>
#include <functional>
#include <unordered_set>
#include <unordered_map>
#include <array>
#include <algorithm>
#include <cstddef>
#include <initializer_list>
#include <memory>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <utility>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <random>
#include <limits>
#include <queue>
#include <iostream>
#include <cctype>
#include <system_error>
#include <regex>
#include <gif_lib.h>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#if __has_include("stbimage.h")
#include "stbimage.h"
#else
#include "stb_image.h"
#endif

// -----------------------------------------------------------------------------
// Embedded connector.h declarations
// -----------------------------------------------------------------------------
namespace fs = std::filesystem;
enum class BehaviourTimingMode {
  Forever = 0,
  AfterDelay = 1,
  ForDuration = 2,
  Repeat = 3
};
enum class BehaviourType {
  Rotate,
  Spin,
  Bob,
  Orbit,
  Follow,
  LookAt,
  Patrol,
  Wander,
  Bounce,
  MoveX,
  MoveY,
  MoveZ,
  SineMove,
  PingPong,
  ScalePulse,
  ColorPulse,
  Fade,
  FaceVelocity,
  Gravity,
  Drag,
  Spring,
  AutoDestroy,
  Float,
  Oscillate,
  Seek,
  Flee,
  Arrive,
  KeepDistance,
  RandomTurn
};
struct BehaviourComponent {
  BehaviourType type = BehaviourType::Rotate;
  bool enabled = true, initialized = false, reverse = false;
  bool timingFinished = false, timingWasEnabled = true;
  BehaviourTimingMode timingMode = BehaviourTimingMode::Forever;
  float startDelay = 0.0f, activeDuration = 2.0f, repeatInterval = 5.0f;
  float timingElapsed = 0.0f;
  float speed = 1.0f, amplitude = 1.0f, frequency = 1.0f;
  float duration = 3.0f, timer = 0.0f, phase = 0.0f;
  float minimum = -2.0f, maximum = 2.0f;
  std::string setName;
  glm::vec3 vector{0.0f, 1.0f, 0.0f};
  glm::vec3 origin{0.0f};
  glm::vec3 baseScale{1.0f};
  glm::vec3 baseColor3D{1.0f};
  glm::vec4 baseColor2D{1.0f};
  glm::vec2 baseSize{120.0f, 90.0f};
  std::string target;
};
static const char *BehaviourTypeName(BehaviourType t) {
  switch (t) {
  case BehaviourType::Rotate:
    return "Rotate";
  case BehaviourType::Spin:
    return "Spin";
  case BehaviourType::Bob:
    return "Bob";
  case BehaviourType::Orbit:
    return "Orbit";
  case BehaviourType::Follow:
    return "Follow";
  case BehaviourType::LookAt:
    return "Look At";
  case BehaviourType::Patrol:
    return "Patrol";
  case BehaviourType::Wander:
    return "Wander";
  case BehaviourType::Bounce:
    return "Bounce";
  case BehaviourType::MoveX:
    return "Move X";
  case BehaviourType::MoveY:
    return "Move Y";
  case BehaviourType::MoveZ:
    return "Move Z";
  case BehaviourType::SineMove:
    return "Sine Move";
  case BehaviourType::PingPong:
    return "Ping Pong";
  case BehaviourType::ScalePulse:
    return "Scale Pulse";
  case BehaviourType::ColorPulse:
    return "Color Pulse";
  case BehaviourType::Fade:
    return "Fade";
  case BehaviourType::FaceVelocity:
    return "Face Velocity";
  case BehaviourType::Gravity:
    return "Gravity";
  case BehaviourType::Drag:
    return "Drag";
  case BehaviourType::Spring:
    return "Spring";
  case BehaviourType::AutoDestroy:
    return "Auto Destroy";
  case BehaviourType::Float:
    return "Float";
  case BehaviourType::Oscillate:
    return "Oscillate";
  case BehaviourType::Seek:
    return "Seek";
  case BehaviourType::Flee:
    return "Flee";
  case BehaviourType::Arrive:
    return "Arrive";
  case BehaviourType::KeepDistance:
    return "Keep Distance";
  case BehaviourType::RandomTurn:
    return "Random Turn";
  }
  return "Behaviour";
}
struct MovementSettings {
  std::string forwardKey = "W", backwardKey = "S", leftKey = "A",
              rightKey = "D", jumpKey = "Space", dashKey = "Left Shift";
  float speed = 5, acceleration = 20, deceleration = 15, jumpForce = 8,
        dashSpeed = 15, dashDuration = .2f, dashCooldown = 1;
  bool enabled = true, movementEnabled = true, jumpEnabled = true,
       dashEnabled = true, cameraRelative = true, rotateTowardsMovement = false,
       allowAirControl = true, allowDiagonalMovement = true;
};
enum class SpriteShape { Rectangle, Circle };
struct ObjectTags {
  std::unordered_set<std::string> values;
  void Add(const std::string &tag) {
    if (!tag.empty())
      values.insert(tag);
  }
  void Remove(const std::string &tag) { values.erase(tag); }
  bool Has(const std::string &tag) const { return values.count(tag) != 0; }
  void Clear() { values.clear(); }
};
struct Sprite {
  SpriteShape shape = SpriteShape::Rectangle;
  bool vertexHitbox = true;
  float bounce = 0.12f, friction = 0.45f;
  std::string name = "Sprite";
  glm::vec2 position{0, 0}, size{120, 90}, velocity{0, 0};
  ImVec4 color{0.2f, 0.6f, 1.0f, 1.0f};
  float angle = 0.0f;
  bool physics = false, fixed = false, visible = true, locked = false,
       trigger = false;
  bool gravityEnabled = false;
  float mass = 1.0f, gravityScale = 1.0f, linearDamping = 0.14f;
  GLuint texture = 0;
  std::string texturePath;
  ObjectTags tags;
  MovementSettings movement;
  std::vector<BehaviourComponent> behaviours;
  // Animated GIF frames are owned by the sprite and released with the
  // sprite/scene.
  std::vector<GLuint> gifFrames;
  std::vector<float> gifFrameDurations;
  float gifElapsed = 0.0f;
  size_t gifFrame = 0;
  bool gifPlaying = true, gifLoop = true;
};
struct NavigationAgent {
  bool enabled = false, loop = false, recalculate = true;
  float speed = 3.5f, tolerance = 0.18f, agentRadius = 0.35f;
  std::vector<glm::vec3> waypoints;
  std::vector<glm::vec3> path;
  size_t waypointIndex = 0, pathIndex = 0;
};
struct PhysicsBody3D {
  bool enabled = false, useGravity = true, isKinematic = false,
       grounded = false;
  float mass = 1.0f, density = 1.0f, friction = 0.65f, restitution = 0.05f;
  float gravityScale = 1.0f, linearDamping = 0.08f;
  glm::vec3 velocity{0.0f}, force{0.0f};
};
struct TransformKeyframe3D {
  float time = 0.0f;
  glm::vec3 position{0.0f}, rotation{0.0f}, scale{1.0f};
};
struct TransformAnimation3D {
  std::string name = "Animation";
  std::vector<TransformKeyframe3D> keys;
  float duration = 1.0f, time = 0.0f, speed = 1.0f;
  bool playing = false, loop = true;
};
enum class PrimitiveType : int { Cube, Sphere, Cylinder, Cone, Plane, Terrain };
enum class StudioCameraController : int {
  Manual = 0,
  FirstPerson = 1,
  ThirdPerson = 2,
  Cinematic = 3
};
struct StudioCameraSettings {
  StudioCameraController controller = StudioCameraController::Manual;
  float fieldOfView = 60.0f;
  float nearClip = 0.05f;
  float farClip = 1000.0f;
  std::string targetObject;
  float eyeHeight = 1.7f;
  float moveSpeed = 6.0f;
  float mouseSensitivity = 0.12f;
  float followDistance = 7.0f;
  float followHeight = 2.5f;
  float lookHeight = 1.0f;
  float smoothing = 8.0f;
  float orbitYaw = 180.0f;
  float orbitPitch = 12.0f;
  glm::vec3 pathStart{0.0f, 3.0f, 8.0f};
  glm::vec3 pathEnd{0.0f, 3.0f, -8.0f};
  float pathDuration = 8.0f;
  float pathTime = 0.0f;
  bool lookAtTarget = true;
};
enum class StudioLightType : int { Directional = 0, Point = 1, Spot = 2 };
struct StudioLightSettings {
  StudioLightType type = StudioLightType::Point;
  glm::vec3 color{1.0f, 0.92f, 0.78f};
  glm::vec3 direction{-0.4f, -1.0f, -0.3f};
  float intensity = 24.0f;
  float range = 30.0f;
  float innerAngle = 18.0f;
  float outerAngle = 28.0f;
  bool enabled = true;
};
struct Object3D {
  std::string name = "Cube";
  glm::vec3 position{0, 0, 0}, rotation{0, 0, 0}, scale{1, 1, 1},
      color{0.35f, 0.65f, 1.0f};
  bool isModel = false;
  int modelId = -1;
  bool isCamera = false;
  StudioCameraSettings camera;
  bool isLight = false;
  StudioLightSettings light;
  std::string parentName;
  glm::vec3 localPosition{0.0f}, localRotation{0.0f}, localScale{1.0f};
  bool hierarchyLocalInitialized = false;
  // Both names are used by the legacy gameplay and newer editor code. Keep
  // them as aliases so they cannot drift out of sync.
  union {
    PrimitiveType primitive = PrimitiveType::Cube;
    int primitiveType;
  };
  bool visible = true;
  ObjectTags tags;
  MovementSettings movement;
  bool colliderEnabled = true;
  NavigationAgent navigation;
  PhysicsBody3D physics;
  std::vector<BehaviourComponent> behaviours;
  TransformAnimation3D animation;
  float metallic = 0.0f, roughness = 0.55f, ao = 1.0f;
  bool healthEnabled = true;
  float health = 100.0f, maxHealth = 100.0f;
};
struct Projectile3D {
  std::string owner;
  glm::vec3 position{0}, velocity{0};
  float radius = 0.12f, lifetime = 5.0f, age = 0.0f, damage = 20.0f;
  bool active = true;
  ObjectTags tags;
};
struct PulseOrb3D {
  std::string owner;
  glm::vec3 position{0}, velocity{0};
  float age = 0.0f, fuse = 1.15f, blastRadius = 5.0f, damage = 42.0f;
  bool active = true;
};
struct GameplayRuntime {
  bool healthHud = true, grappleActive = false;
  glm::vec3 grappleAnchor{0.0f};
  float blasterCooldown = 0.0f, pulseCooldown = 0.0f;
  std::vector<PulseOrb3D> pulseOrbs;
};
struct FirstPersonCamera {
  bool enabled = false;
  glm::vec3 position{0.0f, 1.7f, 5.0f};
  float yaw = -90.0f, pitch = 0.0f, moveSpeed = 6.0f, mouseSensitivity = 0.12f;
};
struct LightingSettings {
  glm::vec3 sunDirection{0.45f, 1.0f, 0.3f}, sunColor{1.0f, 0.94f, 0.82f};
  float sunStrength = 1.25f;
  glm::vec3 pointPosition{4, 7, 4}, pointColor{0.7f, 0.84f, 1};
  float pointStrength = 32;
  float ambientStrength = 0.30f, specularStrength = 0.36f, shininess = 48,
        exposure = 1, gamma = 2.2f;
};
struct CameraFollowSettings {
  bool enabled = false, smooth = true, lookAtTarget = true;
  std::string targetObject;
  float followSpeed = 5, distance = 7, height = 3, lookHeight = 1;
  glm::vec3 offset{0};
};
enum class TrailMode { Temporary, Permanent, Retractable, Interactive };
struct TrailPoint {
  glm::vec3 position{0};
  float age = 0;
};
struct TrailSettings {
  TrailMode mode = TrailMode::Temporary;
  glm::vec4 startColor{0.2f, .7f, 1, 1}, endColor{.1f, .2f, 1, 0};
  float width = .15f, lifetime = 3, maximumLength = 20, retractSpeed = 5;
  bool collisionEnabled = false, interactable = false, fadeOut = true,
       useObjectColor = false;
  std::string collisionTag, targetTag;
};
struct TrailInstance {
  std::string name = "Raycast Trail", owner;
  TrailSettings settings;
  std::vector<TrailPoint> points;
  bool active = true, retracting = false;
};
enum class UIShape { Rectangle, RoundedRectangle, Circle, Triangle, Custom };
struct UITextStyle {
  std::string font = "Default";
  float fontSize = 18, letterSpacing = 0;
  ImVec4 color{1, 1, 1, 1}, secondaryColor{.2f, .7f, 1, 1};
  bool bold = false, italic = false, underline = false, gradient = false;
  int alignment = 0;
};
struct UIStyle {
  std::string name = "Default";
  UIShape shape = UIShape::RoundedRectangle;
  ImVec4 background{.12f, .14f, .18f, 1}, outlineColor{.3f, .6f, 1, 1};
  float outlineThickness = 1, cornerRadius = 8, transparency = 1;
  bool outlineEnabled = true, useGradient = false, useVertexColors = false;
  std::array<ImVec4, 3> vertexColors = {ImVec4(1, 0, 0, 1), ImVec4(0, 1, 0, 1),
                                        ImVec4(0, 0, 1, 1)};
  UITextStyle text;
};
struct UIComponent {
  std::string name = "Component", type = "Panel", styleName = "Default";
  glm::vec2 position{20, 20}, size{200, 80};
  std::string text = "Text";
  std::string imagePath;
  bool visible = true, enabled = true;
};
struct Studio {
  std::vector<Sprite> sprites;
  std::vector<Object3D> objects;
  int selected2D = -1, selected3D = -1, activeMode = 0;
  bool playing = false, gravity = true, useBlinnPhong = false;
  LightingSettings lighting;
  MovementSettings movement;
  CameraFollowSettings cameraFollow;
  FirstPersonCamera firstPersonCamera;
  std::vector<Projectile3D> projectiles;
  int activeCamera3D = -1;
  GameplayRuntime gameplay;
  TrailSettings raycastTrailSettings;
  std::vector<TrailInstance> trails;
  std::vector<UIStyle> uiStyles;
  std::vector<UIComponent> uiComponents;
  float dt = .016f;
  std::string assetFolder = "Assets";
  std::vector<std::string> messages;
  void Log(const std::string &s) {
    messages.push_back(s);
    if (messages.size() > 250)
      messages.erase(messages.begin());
  }
};

// Shared unique-name helper used by the Studio hierarchy and Engine3D.
static std::string MakeUniqueStudioObjectName(const Studio &s,
                                              const std::string &base) {
  std::string candidate = base;
  int suffix = 2;
  auto exists = [&](const std::string &value) {
    return std::any_of(
        s.objects.begin(), s.objects.end(),
        [&](const Object3D &object) { return object.name == value; });
  };
  while (exists(candidate))
    candidate = base + " " + std::to_string(suffix++);
  return candidate;
}

static void AddBehaviourSet(std::vector<BehaviourComponent> &behaviours,
                            const std::string &setName, bool is2D) {
  auto add = [&](BehaviourType type, float speed, float amplitude,
                 float frequency,
                 glm::vec3 axis = glm::vec3(0.0f, 1.0f, 0.0f)) {
    BehaviourComponent b;
    b.type = type;
    b.setName = setName;
    b.speed = speed;
    b.amplitude = amplitude;
    b.frequency = frequency;
    b.vector = axis;
    behaviours.push_back(std::move(b));
  };

  if (setName == "Hovering Pickup") {
    add(BehaviourType::Bob, 1.0f, is2D ? 14.0f : 0.35f, 1.2f);
    add(BehaviourType::Spin, is2D ? 1.8f : 75.0f, 1.0f, 1.0f);
    add(BehaviourType::ScalePulse, 1.0f, 0.10f, 1.5f);
    add(BehaviourType::ColorPulse, 1.0f, 1.0f, 1.0f);
  } else if (setName == "Patrol Guard") {
    add(BehaviourType::Patrol, is2D ? 75.0f : 1.6f, 1.0f, 1.0f,
        glm::vec3(1.0f, 0.0f, 0.0f));
    add(BehaviourType::ColorPulse, 1.0f, 1.0f, 0.8f);
    auto &patrol = behaviours[behaviours.size() - 2];
    patrol.minimum = 0.0f;
    patrol.maximum = is2D ? 180.0f : 4.0f;
  } else if (setName == "Target Chaser") {
    add(BehaviourType::Seek, is2D ? 110.0f : 3.5f, is2D ? 24.0f : 1.0f, 1.0f);
    add(BehaviourType::LookAt, 1.0f, 1.0f, 1.0f);
  } else if (setName == "Orbiting Spinner") {
    add(BehaviourType::Orbit, 1.2f, is2D ? 65.0f : 2.5f, 1.0f);
    add(BehaviourType::Spin, is2D ? 2.0f : 90.0f, 1.0f, 1.0f);
  } else if (setName == "Fleeing Character") {
    add(BehaviourType::Flee, is2D ? 130.0f : 4.0f, is2D ? 40.0f : 1.0f, 1.0f);
    add(BehaviourType::RandomTurn, is2D ? 1.8f : 65.0f, 1.0f, 1.4f);
  } else if (setName == "Animated Projectile") {
    add(BehaviourType::MoveX, is2D ? 300.0f : 8.0f, 1.0f, 1.0f,
        glm::vec3(1.0f, 0.0f, 0.0f));
    add(BehaviourType::Rotate, is2D ? 3.0f : 150.0f, 1.0f, 1.0f);
    add(BehaviourType::AutoDestroy, 1.0f, 1.0f, 1.0f);
    behaviours.back().duration = 2.5f;
  } else if (setName == "2D Platformer Enemy") {
    add(BehaviourType::Patrol, 90.0f, 1.0f, 1.0f, glm::vec3(1, 0, 0));
    behaviours.back().minimum = -100.0f;
    behaviours.back().maximum = 100.0f;
    add(BehaviourType::LookAt, 1.0f, 1.0f, 1.0f);
    add(BehaviourType::ColorPulse, 1.0f, 1.0f, 1.3f);
  } else if (setName == "2D Homing Projectile") {
    add(BehaviourType::Seek, 260.0f, 1.0f, 1.0f);
    add(BehaviourType::FaceVelocity, 1.0f, 1.0f, 1.0f);
    add(BehaviourType::AutoDestroy, 1.0f, 1.0f, 1.0f);
    behaviours.back().duration = 4.0f;
  } else if (setName == "2D Floating Platform") {
    add(BehaviourType::SineMove, 1.0f, 32.0f, 0.8f, glm::vec3(1, 0, 0));
    add(BehaviourType::ColorPulse, 1.0f, 1.0f, 0.6f);
  } else if (setName == "3D Guard") {
    add(BehaviourType::Patrol, 1.8f, 1.0f, 1.0f, glm::vec3(1, 0, 0));
    behaviours.back().minimum = -3.0f;
    behaviours.back().maximum = 3.0f;
    add(BehaviourType::LookAt, 1.0f, 1.0f, 1.0f);
    add(BehaviourType::FaceVelocity, 1.0f, 1.0f, 1.0f);
  }
  // Basic continuous movement presets. Speed is pixels/second in 2D and
  // world units/second in 3D.
  else if (setName == "Move Right")
    add(BehaviourType::MoveX, is2D ? 180.0f : 3.5f, 1.0f, 1.0f);
  else if (setName == "Move Left")
    add(BehaviourType::MoveX, is2D ? -180.0f : -3.5f, 1.0f, 1.0f);
  else if (setName == "Move Up")
    add(BehaviourType::MoveY, is2D ? -180.0f : 3.5f, 1.0f, 1.0f);
  else if (setName == "Move Down")
    add(BehaviourType::MoveY, is2D ? 180.0f : -3.5f, 1.0f, 1.0f);
  else if (setName == "Move Forward")
    add(BehaviourType::MoveZ, -3.5f, 1.0f, 1.0f);
  else if (setName == "Move Backward")
    add(BehaviourType::MoveZ, 3.5f, 1.0f, 1.0f);
  else if (setName == "Strafe Left")
    add(BehaviourType::MoveX, -3.5f, 1.0f, 1.0f);
  else if (setName == "Strafe Right")
    add(BehaviourType::MoveX, 3.5f, 1.0f, 1.0f);
  else if (setName == "Move Diagonally") {
    const float diagonalSpeed = is2D ? 127.28f : 2.47f;
    add(BehaviourType::MoveX, diagonalSpeed, 1.0f, 1.0f);
    add(BehaviourType::MoveY, is2D ? -diagonalSpeed : diagonalSpeed, 1.0f,
        1.0f);
  } else if (setName == "Grapple Pull") {
    add(BehaviourType::Seek, is2D ? 260.0f : 7.0f, 1.0f, 1.0f);
    add(BehaviourType::LookAt, 1.0f, 1.0f, 1.0f);
  } else if (setName == "Connected Rope Tether") {
    // Distance constraint toward a chosen anchor. The editor does not draw a
    // rope mesh yet; this preset supplies the tether-like movement behaviour.
    add(BehaviourType::KeepDistance, is2D ? 180.0f : 4.0f, is2D ? 120.0f : 3.0f,
        1.0f);
  } else if (setName == "Path Follow") {
    add(BehaviourType::Patrol, is2D ? 100.0f : 2.5f, 1.0f, 1.0f,
        glm::vec3(1.0f, 0.0f, 0.0f));
    behaviours.back().minimum = 0.0f;
    behaviours.back().maximum = is2D ? 240.0f : 6.0f;
    add(BehaviourType::LookAt, 1.0f, 1.0f, 1.0f);
  }
}

static bool BehaviourTimingActive(BehaviourComponent &b, float dt) {
  if (!b.enabled) {
    b.timingWasEnabled = false;
    return false;
  }
  if (!b.timingWasEnabled) {
    if (b.timingFinished) {
      b.timingElapsed = 0.0f;
      b.timer = 0.0f;
      b.initialized = false;
      b.timingFinished = false;
    }
    b.timingWasEnabled = true;
  }
  b.timingElapsed += std::max(0.0f, dt);
  switch (b.timingMode) {
  case BehaviourTimingMode::Forever:
    return true;
  case BehaviourTimingMode::AfterDelay:
    return b.timingElapsed >= std::max(0.0f, b.startDelay);
  case BehaviourTimingMode::ForDuration:
    if (b.timingElapsed >= std::max(0.0f, b.activeDuration)) {
      b.timingFinished = true;
      b.enabled = false;
      b.timingWasEnabled = false;
      return false;
    }
    return true;
  case BehaviourTimingMode::Repeat: {
    const float interval = std::max(0.001f, b.repeatInterval);
    const float phase = std::fmod(b.timingElapsed, interval);
    const float start = std::clamp(b.startDelay, 0.0f, interval);
    const float end =
        std::min(interval, start + std::max(0.0f, b.activeDuration));
    return phase >= start && phase < end;
  }
  }
  return true;
}

static void
DrawBehaviourComponents(std::vector<BehaviourComponent> &behaviours,
                        bool is2D = false,
                        const std::vector<std::string> &targetNames = {}) {
  if (!ImGui::CollapsingHeader("Behaviours", ImGuiTreeNodeFlags_DefaultOpen))
    return;

  static char behaviourSearch[96] = {};
  static char targetSearch[96] = {};
  static const char *names[] = {
      "Rotate",     "Spin",          "Bob",         "Orbit",
      "Follow",     "Look At",       "Patrol",      "Wander",
      "Bounce",     "Move X",        "Move Y",      "Move Z",
      "Sine Move",  "Ping Pong",     "Scale Pulse", "Color Pulse",
      "Fade",       "Face Velocity", "Gravity",     "Drag",
      "Spring",     "Auto Destroy",  "Float",       "Oscillate",
      "Seek",       "Flee",          "Arrive",      "Keep Distance",
      "Random Turn"};

  ImGui::TextDisabled(
      "Attach behaviours explicitly. Nothing is added automatically.");
  const float pickerButtonWidth =
      (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x) *
      0.5f;
  if (ImGui::Button("+ Add Behaviour", ImVec2(pickerButtonWidth, 28.0f))) {
    behaviourSearch[0] = '\0';
    ImGui::OpenPopup("AddBehaviourPicker");
  }
  if (ImGui::BeginPopup("AddBehaviourPicker")) {
    ImGui::TextUnformatted("Add Behaviour");
    ImGui::SetNextItemWidth(-1.0f);
    ImGui::InputTextWithHint("##BehaviourSearch", "Search behaviours...",
                             behaviourSearch, sizeof(behaviourSearch));
    ImGui::Separator();
    const std::string filter = behaviourSearch;
    bool any = false;
    for (int i = 0; i < IM_ARRAYSIZE(names); ++i) {
      const std::string name = names[i];
      if (!filter.empty() && name.find(filter) == std::string::npos)
        continue;
      // Keep the 2D/3D picker useful without inventing a second behaviour
      // catalogue.
      if (is2D && i == 11)
        continue;
      any = true;
      if (ImGui::Selectable(names[i])) {
        BehaviourComponent b;
        b.type = static_cast<BehaviourType>(i);
        behaviours.push_back(std::move(b));
        ImGui::CloseCurrentPopup();
      }
    }
    if (!any)
      ImGui::TextDisabled("No matching behaviours.");
    ImGui::EndPopup();
  }
  ImGui::SameLine();
  if (ImGui::Button("+ Add Preset", ImVec2(-1.0f, 28.0f)))
    ImGui::OpenPopup("BehaviourPresetPicker");
  if (ImGui::BeginPopup("BehaviourPresetPicker")) {
    ImGui::TextUnformatted("Common Behaviour Presets");
    ImGui::TextDisabled("Presets add editable mini-behaviours. Select target "
                        "objects inside them.");
    ImGui::Separator();
    const char *presets[] = {
        "Grapple Pull",     "Connected Rope Tether", "Path Follow",
        "Patrol Guard",     "Chase Target",          "Fleeing Character",
        "Wander",           "Hovering Pickup",       "Projectile",
        "Orbiting Spinner", "Floating Platform",     "Object Follow"};
    for (const char *preset : presets) {
      if (ImGui::Selectable(preset)) {
        const std::string name = preset;
        const size_t first = behaviours.size();
        if (name == "Grapple Pull") {
          AddBehaviourSet(behaviours, "Grapple Pull", is2D);
        } else if (name == "Connected Rope Tether") {
          AddBehaviourSet(behaviours, "Connected Rope Tether", is2D);
        } else if (name == "Path Follow") {
          AddBehaviourSet(behaviours, "Path Follow", is2D);
        } else if (name == "Patrol Guard") {
          AddBehaviourSet(behaviours, is2D ? "2D Platformer Enemy" : "3D Guard",
                          is2D);
        } else if (name == "Chase Target" || name == "Object Follow") {
          AddBehaviourSet(behaviours, "Target Chaser", is2D);
        } else if (name == "Wander") {
          BehaviourComponent b;
          b.type = BehaviourType::Wander;
          b.setName = name;
          behaviours.push_back(b);
        } else if (name == "Hovering Pickup") {
          AddBehaviourSet(behaviours, name, is2D);
        } else if (name == "Projectile") {
          AddBehaviourSet(behaviours,
                          is2D ? "2D Homing Projectile" : "Animated Projectile",
                          is2D);
        } else if (name == "Fleeing Character" || name == "Orbiting Spinner" ||
                   name == "Floating Platform") {
          AddBehaviourSet(behaviours, name, is2D);
        }
        for (size_t j = first; j < behaviours.size(); ++j)
          if (behaviours[j].setName.empty())
            behaviours[j].setName = name;
        ImGui::CloseCurrentPopup();
      }
    }
    ImGui::EndPopup();
  }

  if (behaviours.empty()) {
    ImGui::Spacing();
    ImGui::TextDisabled("No behaviours attached.");
    return;
  }

  for (size_t i = 0; i < behaviours.size(); ++i) {
    auto &b = behaviours[i];
    ImGui::PushID(static_cast<int>(i));
    ImGui::Separator();
    if (!b.setName.empty())
      ImGui::TextDisabled("Preset: %s", b.setName.c_str());
    const bool open = ImGui::TreeNode(BehaviourTypeName(b.type));
    ImGui::SameLine();
    ImGui::Checkbox("Enabled", &b.enabled);
    if (open) {
      const char *timingNames[] = {"Forever", "After delay", "For duration",
                                   "Repeat"};
      int timing = static_cast<int>(b.timingMode);
      ImGui::SetNextItemWidth(180.0f);
      if (ImGui::Combo("Run timing", &timing, timingNames,
                       IM_ARRAYSIZE(timingNames))) {
        b.timingMode = static_cast<BehaviourTimingMode>(timing);
        b.timingElapsed = 0.0f;
        b.timer = 0.0f;
        b.timingFinished = false;
        b.timingWasEnabled = b.enabled;
        b.initialized = false;
      }
      if (b.timingMode == BehaviourTimingMode::AfterDelay)
        ImGui::DragFloat("Start after (seconds)", &b.startDelay, 0.05f, 0.0f,
                         3600.0f);
      else if (b.timingMode == BehaviourTimingMode::ForDuration) {
        ImGui::DragFloat("Run for (seconds)", &b.activeDuration, 0.05f, 0.0f,
                         3600.0f);
      } else if (b.timingMode == BehaviourTimingMode::Repeat) {
        ImGui::DragFloat("Start delay in each cycle", &b.startDelay, 0.05f,
                         0.0f, 3600.0f);
        ImGui::DragFloat("Active time per cycle", &b.activeDuration, 0.05f,
                         0.01f, 3600.0f);
        ImGui::DragFloat("Repeat every (seconds)", &b.repeatInterval, 0.05f,
                         0.05f, 3600.0f);
      }
      ImGui::DragFloat("Speed", &b.speed, 0.05f, -1000.0f, 1000.0f);
      ImGui::DragFloat("Amplitude", &b.amplitude, 0.05f, -1000.0f, 1000.0f);
      ImGui::DragFloat("Frequency", &b.frequency, 0.05f, 0.0f, 30.0f);
      ImGui::DragFloat3("Axis / Offset", &b.vector.x, 0.05f);
      if (b.type == BehaviourType::AutoDestroy || b.type == BehaviourType::Fade)
        ImGui::DragFloat("Effect duration (seconds)", &b.duration, 0.05f, 0.0f,
                         600.0f);
      else
        ImGui::TextDisabled(
            "Runs until disabled, removed, or Play mode stops.");
      if (b.type == BehaviourType::Bounce || b.type == BehaviourType::Patrol ||
          b.type == BehaviourType::PingPong) {
        ImGui::DragFloat("Minimum", &b.minimum, 0.1f);
        ImGui::DragFloat("Maximum", &b.maximum, 0.1f);
      }
      if (b.type == BehaviourType::Follow || b.type == BehaviourType::LookAt ||
          b.type == BehaviourType::Seek || b.type == BehaviourType::Flee ||
          b.type == BehaviourType::Arrive ||
          b.type == BehaviourType::KeepDistance ||
          b.type == BehaviourType::Spring) {
        ImGui::SetNextItemWidth(-1.0f);
        ImGui::InputTextWithHint("##TargetSearch", "Search target objects...",
                                 targetSearch, sizeof(targetSearch));
        if (ImGui::BeginCombo("Target object", b.target.empty()
                                                   ? "Select object..."
                                                   : b.target.c_str())) {
          const std::string targetFilter = targetSearch;
          for (const auto &target : targetNames) {
            if (!targetFilter.empty() &&
                target.find(targetFilter) == std::string::npos)
              continue;
            if (ImGui::Selectable(target.c_str(), b.target == target))
              b.target = target;
          }
          ImGui::EndCombo();
        }
      }
      if (ImGui::Button("Reset behaviour")) {
        b.timer = 0.0f;
        b.timingElapsed = 0.0f;
        b.timingFinished = false;
        b.timingWasEnabled = b.enabled;
        b.phase = 0.0f;
        b.initialized = false;
        b.reverse = false;
      }
      ImGui::SameLine();
      if (ImGui::Button("Remove behaviour")) {
        behaviours.erase(behaviours.begin() + static_cast<long>(i));
        ImGui::TreePop();
        ImGui::PopID();
        break;
      }
      ImGui::TreePop();
    }
    ImGui::PopID();
  }
}
static void TickBehaviour3D(BehaviourComponent &b, Object3D &o,
                            const std::vector<Object3D> &objects, float dt) {
  if (!BehaviourTimingActive(b, dt))
    return;
  b.timer += dt;
  if (!b.initialized) {
    b.origin = o.position;
    b.baseScale = o.scale;
    b.baseColor3D = o.color;
    b.phase = 0;
    b.initialized = true;
  }
  const float wave =
      std::sin(b.timer * std::max(0.0f, b.frequency) * 6.2831853f + b.phase);
  auto targetPosition = [&](glm::vec3 &out) -> bool {
    for (const auto &x : objects)
      if (&x != &o && x.name == b.target) {
        out = x.position;
        return true;
      }
    return false;
  };
  switch (b.type) {
  case BehaviourType::Rotate:
  case BehaviourType::Spin:
    o.rotation += b.vector * (b.speed * dt);
    break;
  case BehaviourType::Bob:
    o.position.y = b.origin.y + wave * b.amplitude;
    break;
  case BehaviourType::Float:
    o.position = b.origin +
                 glm::vec3(std::sin(b.timer * b.frequency * 3.1f) * 0.18f, wave,
                           std::cos(b.timer * b.frequency * 2.3f) * 0.18f) *
                     b.amplitude;
    break;
  case BehaviourType::MoveX:
    o.position.x += b.speed * dt;
    break;
  case BehaviourType::MoveY:
    o.position.y += b.speed * dt;
    break;
  case BehaviourType::MoveZ:
    o.position.z += b.speed * dt;
    break;
  case BehaviourType::SineMove:
  case BehaviourType::Oscillate:
    o.position = b.origin + b.vector * (wave * b.amplitude);
    break;
  case BehaviourType::Orbit: {
    float a = b.timer * b.speed;
    o.position = b.origin + glm::vec3(std::cos(a) * b.amplitude, 0,
                                      std::sin(a) * b.amplitude);
    break;
  }
  case BehaviourType::ScalePulse:
    o.scale =
        glm::max(glm::vec3(.01f), b.baseScale * (1.0f + wave * b.amplitude));
    break;
  case BehaviourType::FaceVelocity:
    if (glm::length(o.physics.velocity) > .01f)
      o.rotation.y = glm::degrees(
          std::atan2(-o.physics.velocity.x, -o.physics.velocity.z));
    break;
  case BehaviourType::Gravity:
    o.physics.enabled = true;
    o.physics.useGravity = true;
    break;
  case BehaviourType::Drag:
    o.physics.velocity *= std::exp(-std::max(0.0f, b.speed) * dt);
    break;
  case BehaviourType::Bounce:
    if (o.position.y < b.minimum && o.physics.velocity.y < 0.0f) {
      o.position.y = b.minimum;
      o.physics.velocity.y = std::abs(o.physics.velocity.y);
    } else if (o.position.y > b.maximum && o.physics.velocity.y > 0.0f) {
      o.position.y = b.maximum;
      o.physics.velocity.y = -std::abs(o.physics.velocity.y);
    }
    break;
  case BehaviourType::Patrol:
  case BehaviourType::PingPong: {
    float span = std::max(.01f, b.maximum - b.minimum);
    float q = std::fmod(b.timer * std::abs(b.speed), span * 2.0f);
    if (q > span)
      q = span * 2 - q;
    o.position = b.origin + b.vector * (b.minimum + q);
    break;
  }
  case BehaviourType::Follow:
  case BehaviourType::Seek:
  case BehaviourType::Arrive:
  case BehaviourType::KeepDistance:
  case BehaviourType::Flee: {
    glm::vec3 p;
    if (targetPosition(p)) {
      glm::vec3 delta = p - o.position;
      float distance = glm::length(delta);
      if (distance > 0.001f) {
        glm::vec3 direction = delta / distance;
        float step = std::max(0.0f, b.speed) * dt;
        if (b.type == BehaviourType::Flee)
          o.position -= direction *
                        std::min(step, distance + std::max(0.0f, b.amplitude));
        else if (b.type == BehaviourType::KeepDistance) {
          const float desired = std::max(0.1f, b.amplitude);
          const float error = distance - desired;
          if (std::abs(error) > 0.02f)
            o.position += direction *
                          std::copysign(std::min(step, std::abs(error)), error);
        } else if (b.type == BehaviourType::Follow) {
          const float blend = 1.0f - std::exp(-std::max(0.0f, b.speed) * dt);
          o.position += delta * blend;
        } else {
          if (b.type == BehaviourType::Arrive)
            step *=
                std::clamp(distance / std::max(0.1f, b.amplitude), 0.0f, 1.0f);
          o.position += direction * std::min(step, distance);
        }
      }
    }
    break;
  }
  case BehaviourType::LookAt: {
    glm::vec3 p;
    if (targetPosition(p)) {
      glm::vec3 d = p - o.position;
      if (glm::length(d) > .001f)
        o.rotation.y = glm::degrees(std::atan2(-d.x, -d.z));
    }
    break;
  }
  case BehaviourType::Spring: {
    glm::vec3 anchor = b.origin;
    if (!b.target.empty())
      targetPosition(anchor);
    glm::vec3 d = anchor - o.position;
    o.physics.velocity +=
        d * (b.speed * dt) - o.physics.velocity * (b.frequency * dt);
    break;
  }
  case BehaviourType::AutoDestroy:
    if (b.timer >= b.duration)
      o.visible = false;
    break;
  case BehaviourType::Wander:
    o.rotation.y += (std::sin(b.timer * b.frequency) +
                     0.45f * std::sin(b.timer * b.frequency * 2.17f)) *
                    b.speed * dt;
    break;
  case BehaviourType::RandomTurn:
    o.rotation.y += std::sin(b.timer * b.frequency) * b.speed * dt;
    break;
  case BehaviourType::Fade: {
    const float alpha =
        std::clamp(1.0f - b.timer / std::max(.001f, b.duration), 0.0f, 1.0f);
    o.color = b.baseColor3D * alpha;
    if (alpha <= 0.0f)
      o.visible = false;
    break;
  }
  case BehaviourType::ColorPulse:
    o.color = glm::mix(b.baseColor3D, glm::vec3(1.0f), 0.5f + 0.5f * wave);
    break;
  }
}
static void TickBehaviour2D(BehaviourComponent &b, Sprite &o,
                            const std::vector<Sprite> &sprites, float dt) {
  if (!BehaviourTimingActive(b, dt))
    return;
  b.timer += dt;
  if (!b.initialized) {
    b.origin = glm::vec3(o.position, 0);
    b.baseSize = o.size;
    b.baseColor2D = glm::vec4(o.color.x, o.color.y, o.color.z, o.color.w);
    b.initialized = true;
  }
  const float wave =
      std::sin(b.timer * std::max(0.0f, b.frequency) * 6.2831853f + b.phase);
  auto findTarget = [&](glm::vec2 &out) -> bool {
    for (const auto &x : sprites)
      if (&x != &o && x.name == b.target && x.visible) {
        out = x.position;
        return true;
      }
    return false;
  };
  switch (b.type) {
  case BehaviourType::Rotate:
  case BehaviourType::Spin:
    o.angle += b.speed * dt;
    break;
  case BehaviourType::Bob:
    o.position.y = b.origin.y + wave * b.amplitude;
    break;
  case BehaviourType::Float:
    o.position =
        glm::vec2(b.origin) +
        glm::vec2(std::sin(b.timer * b.frequency * 2.1f) * 0.18f, wave) *
            b.amplitude;
    break;
  case BehaviourType::MoveX:
    o.position.x += b.speed * dt;
    break;
  case BehaviourType::MoveY:
    o.position.y += b.speed * dt;
    break;
  case BehaviourType::SineMove:
  case BehaviourType::Oscillate:
    o.position = glm::vec2(b.origin) + glm::vec2(b.vector) * wave * b.amplitude;
    break;
  case BehaviourType::Orbit: {
    float a = b.timer * b.speed;
    o.position =
        glm::vec2(b.origin) + glm::vec2(std::cos(a), std::sin(a)) * b.amplitude;
    break;
  }
  case BehaviourType::ScalePulse:
    o.size = glm::max(glm::vec2(1), b.baseSize * (1.0f + wave * b.amplitude));
    break;
  case BehaviourType::Drag:
    o.velocity *= std::exp(-std::max(0.0f, b.speed) * dt);
    break;
  case BehaviourType::Gravity:
    o.physics = true;
    o.gravityScale = 1.0f;
    o.gravityEnabled = true;
    break;
  case BehaviourType::Bounce: {
    const float lower = b.origin.y + b.minimum;
    const float upper = b.origin.y + b.maximum;
    if (o.position.y < lower && o.velocity.y < 0.0f) {
      o.position.y = lower;
      o.velocity.y = std::abs(o.velocity.y);
    } else if (o.position.y > upper && o.velocity.y > 0.0f) {
      o.position.y = upper;
      o.velocity.y = -std::abs(o.velocity.y);
    }
    break;
  }
  case BehaviourType::Patrol:
  case BehaviourType::PingPong: {
    const float low = std::min(b.minimum, b.maximum),
                high = std::max(b.minimum, b.maximum);
    const float span = std::max(.01f, high - low);
    float q = std::fmod(b.timer * std::abs(b.speed), span * 2.0f);
    if (q > span)
      q = span * 2.0f - q;
    o.position = glm::vec2(b.origin) + glm::vec2(b.vector) * (low + q);
    break;
  }
  case BehaviourType::FaceVelocity:
    if (glm::length(o.velocity) > .01f)
      o.angle = std::atan2(o.velocity.y, o.velocity.x);
    break;
  case BehaviourType::Fade: {
    const float alpha =
        std::clamp(1.0f - b.timer / std::max(.001f, b.duration), 0.0f, 1.0f);
    o.color.w = b.baseColor2D.w * alpha;
    if (alpha <= 0.0f)
      o.visible = false;
    break;
  }
  case BehaviourType::ColorPulse: {
    float v = .5f + .5f * wave;
    o.color.x = b.baseColor2D.x + (1.0f - b.baseColor2D.x) * v;
    o.color.y = b.baseColor2D.y + (1.0f - b.baseColor2D.y) * v;
    o.color.z = b.baseColor2D.z + (1.0f - b.baseColor2D.z) * v;
    break;
  }
  case BehaviourType::AutoDestroy:
    if (b.timer >= b.duration)
      o.visible = false;
    break;
  case BehaviourType::Wander:
    o.angle += (std::sin(b.timer * b.frequency) +
                0.45f * std::sin(b.timer * b.frequency * 2.17f)) *
               b.speed * dt;
    break;
  case BehaviourType::RandomTurn:
    o.angle += std::sin(b.timer * b.frequency) * b.speed * dt;
    break;
  case BehaviourType::Follow:
  case BehaviourType::Seek:
  case BehaviourType::Arrive:
  case BehaviourType::KeepDistance:
  case BehaviourType::Flee: {
    glm::vec2 p;
    if (findTarget(p)) {
      glm::vec2 delta = p - o.position;
      float distance = glm::length(delta);
      if (distance > 0.001f) {
        glm::vec2 direction = delta / distance;
        float step = std::max(0.0f, b.speed) * dt;
        if (b.type == BehaviourType::Flee)
          o.position -= direction *
                        std::min(step, distance + std::max(0.0f, b.amplitude));
        else if (b.type == BehaviourType::KeepDistance) {
          const float desired = std::max(1.0f, b.amplitude);
          const float error = distance - desired;
          if (std::abs(error) > 1.0f)
            o.position += direction *
                          std::copysign(std::min(step, std::abs(error)), error);
        } else if (b.type == BehaviourType::Follow) {
          const float blend = 1.0f - std::exp(-std::max(0.0f, b.speed) * dt);
          o.position += delta * blend;
        } else {
          if (b.type == BehaviourType::Arrive)
            step *=
                std::clamp(distance / std::max(1.0f, b.amplitude), 0.0f, 1.0f);
          o.position += direction * std::min(step, distance);
        }
      }
    }
    break;
  }
  case BehaviourType::LookAt: {
    glm::vec2 p;
    if (findTarget(p)) {
      glm::vec2 d = p - o.position;
      if (glm::length(d) > .001f)
        o.angle = std::atan2(d.y, d.x);
    }
    break;
  }
  case BehaviourType::Spring: {
    glm::vec2 anchor = glm::vec2(b.origin);
    if (!b.target.empty())
      findTarget(anchor);
    glm::vec2 d = anchor - o.position;
    o.velocity += d * (b.speed * dt) - o.velocity * (b.frequency * dt);
    break;
  }
  default:
    break;
  }
}
namespace Engine2D {
bool Init(Studio &);
void Event(Studio &, const SDL_Event &);
void Update(Studio &, float);
void Draw(Studio &);
void Inspector(Studio &);
bool IsTouching(const Studio &, const std::string &, const std::string &);
bool IsGrounded(const Studio &, const std::string &);
void Shutdown(Studio &);
} // namespace Engine2D
namespace Engine3D {
bool Init(Studio &);
void Event(Studio &, const SDL_Event &);
void Update(Studio &, float);
void Draw(Studio &);
void Inspector(Studio &);
int LoadModel(Studio &, const std::string &);
void Shutdown(Studio &);
bool SetDestination(Studio &, const std::string &, const glm::vec3 &);
bool SetWaypoints(Studio &, const std::string &, const std::vector<glm::vec3> &,
                  bool loop = false);
bool FireProjectile(Studio &, const std::string &, const glm::vec3 &,
                    const glm::vec3 &, float speed = 24.0f, float radius = .12f,
                    float lifetime = 5.0f);
} // namespace Engine3D
namespace Assets {
bool Init(Studio &);
void Update(Studio &, float);
void Draw(Studio &);
void AcceptDrop(Studio &, const char *);
GLuint LoadTexture(Studio &, const std::string &);
void Shutdown(Studio &);
} // namespace Assets

// -----------------------------------------------------------------------------
// Embedded behaviour_system.h declarations
// -----------------------------------------------------------------------------
namespace MyLogic {
enum class Domain { ThreeD = 0, TwoD = 1 };
enum class ConditionKind {
  Always,
  KeyHeld,
  Collision,
  DistanceLess,
  Every,
  Delay,
  Raycast,
  TimedWindow
};
enum class TargetSelector { Object, Tag, Colour };
enum class ActionKind {
  Move,
  MoveTo,
  MoveForward,
  LookAt,
  Rotate,
  FollowObject,
  ApplyForce,
  SetVelocity,
  SetPosition,
  SetRotation,
  SetScale,
  SpawnObject,
  DestroyObject,
  PlayTone,
  SetVariable,
  AddVariable,
  Custom,
  Jump,
  SetGravity,
  LegacyDisabled,
  Dash,
  Teleport,
  Stop,
  SetVisible,
  Shoot
};
struct Condition {
  ConditionKind kind = ConditionKind::Always;
  std::string objectA, objectB, key;
  float value = 0.0f;
  float duration = 3.0f;
  TargetSelector selectorA = TargetSelector::Object,
                 selectorB = TargetSelector::Object;
  std::string tagA, tagB;
  glm::vec3 colourA{1.0f}, colourB{1.0f};
  float colourTolerance = 0.08f;
};
struct Action {
  ActionKind kind = ActionKind::MoveForward;
  bool enabled = true;
  std::string target, other, text;
  glm::vec3 vector{0.0f};
  float value = 0.0f;
  std::vector<float> customNumbers;
  std::vector<std::string> customStrings;
};
struct Event {
  std::string name = "Behaviour";
  Domain domain = Domain::ThreeD;
  bool enabled = true;
  bool useAnd = true;
  bool once = false;
  std::vector<Condition> conditions;
  std::vector<Action> actions;
  std::vector<Event> subEvents;
};
struct Host {
  std::function<bool(const std::string &)> keyHeld;
  std::function<bool(Domain, const std::string &, glm::vec3 &)> getPosition;
  std::function<bool(Domain, const std::string &, glm::vec3 &)> getRotation;
  std::function<bool(Domain, const std::string &, glm::vec3)> setPosition;
  std::function<bool(Domain, const std::string &, glm::vec3)> setRotation;
  std::function<bool(Domain, const std::string &, glm::vec3)> setScale;
  std::function<bool(Domain, const std::string &, glm::vec3)> setVelocity;
  std::function<bool(Domain, const std::string &, glm::vec3, float)> applyForce;
  std::function<bool(Domain, const std::string &, float)> jump;
  std::function<bool(Domain, const std::string &, bool)> setGravity;
  std::function<bool(Domain, const std::string &, bool)> setVisible;
  std::function<bool(Domain, const std::string &, float)> dash;
  std::function<bool(Domain, const std::string &, const std::string &, float,
                     bool &)>
      raycast;
  std::function<bool(Domain, const std::string &, const std::string &, bool &)>
      isTouching;
  std::function<std::vector<std::string>(Domain, TargetSelector,
                                         const std::string &, glm::vec3, float)>
      findTargets;
  std::function<bool(Domain, const std::string &, const std::string &, float &)>
      distance;
  std::function<bool(Domain, const std::string &, const std::string &)> destroy;
  std::function<bool(Domain, const std::string &, const std::string &)> spawn;
  std::function<void(float, float)> playTone;
  std::function<void(const std::string &)> log;
  std::function<std::vector<std::string>(Domain)> listObjects;
  std::function<bool(Domain, const std::string &, const std::string &, float,
                     bool)>
      shoot;
};
using CustomFunction = std::function<bool(const Action &, Domain, const Host &,
                                          float, std::string &)>;
class Runtime {
public:
  std::vector<Event> visualEvents;
  std::vector<std::string> functionNames;
  void RegisterFunction(const std::string &, CustomFunction);
  bool CompileScript(const std::string &, const std::string &, Domain);
  void Tick(const Host &, float);
  void ResetPlayState();
  bool Save(const std::string &, std::string &) const;
  bool Load(const std::string &, const std::string &, Domain, std::string &);
  const std::string &ScriptSource() const { return scriptSource; }
  Domain ScriptDomain() const { return scriptDomain; }
  size_t ScriptEventCount() const { return scriptEvents.size(); }
  const std::vector<std::string> &Errors() const { return errors; }

private:
  std::unordered_map<std::string, CustomFunction> customFunctions;
  std::vector<std::string> errors;
  std::string scriptSource, scriptDefaultObject;
  Domain scriptDomain = Domain::ThreeD;
  std::vector<Event> scriptEvents;
  std::unordered_map<std::string, float> variables, elapsed;
  std::unordered_set<std::string> firedOnce, reported;
  void LogOnce(const Host &, const std::string &, const std::string &);
  bool Evaluate(const Event &, const Host &, float, const std::string &);
  void RunAction(const Action &, Domain, const Host &, float,
                 const std::string &);
  void RunEvent(const Event &, const Host &, float, const std::string &);
};
} // namespace MyLogic

// ===== ORIGINAL FILE: combinedengine.cpp =====

// MATRIX + CAMERA + PHYSICS FOUNDATION
// This version keeps the renderer and editor structure, but uses
// temporary keyboard controls for object transforms.
// Raycasting is now used for mouse picking and hover highlighting.
//
// 1 = Move object
// 2 = Rotate object
// 3 = Scale object
// 4 = Camera

// main.cpp
// Engine 3D - First Editor Foundation
//
// Features:
//   - SDL3 window + OpenGL 4.6
//   - GLAD
//   - GLM
//   - Dear ImGui
//   - Unity-style editor layout
//   - Hierarchy
//   - Inspector
//   - Scene/Game viewport
//   - Transform editing
//   - Basic camera
//   - Grid
//   - Cube rendering
//   - Component search
//   - Mouse raycasting / object picking
//   - Hover highlighting
//
// Build:
//   cmake -S . -B build -G Ninja
//   cmake --build build
//
// Run:
//   ./build/engine

// Optional 2D canvas, imported-model viewer, and asset browser modules.
// Original 3D renderer, streaming terrain and physics below remain intact.

static constexpr int START_W = 1440;
static constexpr int START_H = 850;

static constexpr float PI = 3.14159265358979323846f;

// Utility

static float ClampF(float v, float lo, float hi) {
  return std::max(lo, std::min(v, hi));
}

// Transform

struct Transform {
  glm::vec3 position{0.0f, 0.0f, 0.0f};
  glm::vec3 rotation{0.0f, 0.0f, 0.0f};
  glm::vec3 scale{1.0f, 1.0f, 1.0f};

  glm::mat4 RotationMatrix() const {
    glm::mat4 r(1.0f);
    r = glm::rotate(r, glm::radians(rotation.x), glm::vec3(1, 0, 0));
    r = glm::rotate(r, glm::radians(rotation.y), glm::vec3(0, 1, 0));
    r = glm::rotate(r, glm::radians(rotation.z), glm::vec3(0, 0, 1));
    return r;
  }

  glm::mat4 Matrix() const {
    glm::mat4 m = glm::translate(glm::mat4(1.0f), position);
    m *= RotationMatrix();
    m = glm::scale(m, glm::max(scale, glm::vec3(0.001f)));
    return m;
  }
};

// Components

struct Components {
  bool transform = true;
  bool meshRenderer = true;

  bool material = true;
  bool light = false;

  bool physics = false;
  bool hitbox = false;
  bool raycastTarget = true;
  bool audioSource = false;
};

enum class CameraControllerType : int {
  Manual = 0,
  FirstPerson = 1,
  ThirdPerson = 2,
  Cinematic = 3
};

struct CameraComponent {
  float fieldOfView = 60.0f;
  float nearClip = 0.05f;
  float farClip = 10000.0f;
  bool enabled = true;
  CameraControllerType controller = CameraControllerType::Manual;
  std::string targetObject;
  float moveSpeed = 6.0f;
  float mouseSensitivity = 0.12f;
  float followDistance = 7.0f;
  float followHeight = 2.5f;
  float lookHeight = 1.0f;
  float smoothing = 8.0f;
  float orbitSpeed = 1.0f;
  float orbitYaw = 180.0f;
  float orbitPitch = 12.0f;
  float cinematicDuration = 8.0f;
  float cinematicTime = 0.0f;
  glm::vec3 cinematicStart{0.0f, 3.0f, 8.0f};
  glm::vec3 cinematicEnd{0.0f, 3.0f, -8.0f};
  bool lookAtTarget = true;
};

// Scene Object

// 2D Physics

//
// The 2D world is deliberately independent from the 3D rigid-body
// world.  It uses the same fixed-step philosophy, but only simulates
// X/Y motion.  This makes it useful for platformers, top-down games,
// UI-like physics toys, and a future 2D game mode without contaminating
// the 3D Transform/physics code.

enum class PhysicsShape2D { Box, Circle };

struct PhysicsBody2D {
  PhysicsShape2D shape = PhysicsShape2D::Box;

  bool enabled = true;
  bool isKinematic = false;
  bool useGravity = true;
  bool isTrigger = false;

  float mass = 1.0f;
  float density = 1.0f;
  float restitution = 0.20f;
  float friction = 0.70f;
  float gravityScale = 1.0f;
  float linearDamping = 0.02f;

  glm::vec2 position{0.0f};
  glm::vec2 velocity{0.0f};
  glm::vec2 force{0.0f};

  // Box = half extents. Circle = x component is radius.
  glm::vec2 halfExtents{0.5f, 0.5f};
  float radius = 0.5f;

  bool grounded = false;
};

struct PhysicsObject2D {
  std::string name;
  PhysicsBody2D body;
  glm::vec3 color{0.70f, 0.78f, 0.92f};
  bool selected = false;
};

static std::vector<PhysicsObject2D> gPhysics2D;
static double gPhysics2DAccumulator = 0.0;
static bool gPhysics2DPlaying = true;
static int gPhysics2DSelected = -1;
static float gPhysics2DGravity = -9.81f;
static int gPhysics2DSolverIterations = 8;

static float Physics2DInvMass(const PhysicsBody2D &b) {
  if (!b.enabled || b.isKinematic || b.mass <= 0.0f)
    return 0.0f;
  return 1.0f / b.mass;
}

static void RefreshPhysics2DMass(PhysicsBody2D &b) {
  if (b.shape == PhysicsShape2D::Circle) {
    const float area = PI * b.radius * b.radius;
    b.mass = std::max(0.01f, area * std::max(0.001f, b.density));
  } else {
    const float area = 4.0f * std::abs(b.halfExtents.x * b.halfExtents.y);
    b.mass = std::max(0.01f, area * std::max(0.001f, b.density));
  }
}

static void ClearForces2D(std::vector<PhysicsObject2D> &objects) {
  for (auto &object : objects)
    object.body.force = glm::vec2(0.0f);
}

struct Collision2D {
  bool hit = false;
  glm::vec2 normal{0.0f}; // points from A toward B
  float penetration = 0.0f;
};

static Collision2D CollideBoxBox2D(const PhysicsBody2D &a,
                                   const PhysicsBody2D &b) {
  const glm::vec2 d = b.position - a.position;
  const glm::vec2 overlap = a.halfExtents + b.halfExtents - glm::abs(d);

  if (overlap.x <= 0.0f || overlap.y <= 0.0f)
    return {};

  Collision2D c;
  c.hit = true;

  if (overlap.x < overlap.y) {
    c.penetration = overlap.x;
    c.normal = glm::vec2(d.x >= 0.0f ? 1.0f : -1.0f, 0.0f);
  } else {
    c.penetration = overlap.y;
    c.normal = glm::vec2(0.0f, d.y >= 0.0f ? 1.0f : -1.0f);
  }
  return c;
}

static Collision2D CollideCircleCircle2D(const PhysicsBody2D &a,
                                         const PhysicsBody2D &b) {
  const glm::vec2 d = b.position - a.position;
  const float distSq = glm::dot(d, d);
  const float radiusSum = a.radius + b.radius;

  if (distSq >= radiusSum * radiusSum)
    return {};

  Collision2D c;
  c.hit = true;

  if (distSq > 0.000001f) {
    const float dist = std::sqrt(distSq);
    c.normal = d / dist;
    c.penetration = radiusSum - dist;
  } else {
    c.normal = glm::vec2(0.0f, 1.0f);
    c.penetration = radiusSum;
  }
  return c;
}

static Collision2D CollideBoxCircle2D(const PhysicsBody2D &box,
                                      const PhysicsBody2D &circle,
                                      bool boxIsA) {
  const glm::vec2 local = circle.position - box.position;
  const glm::vec2 closest =
      glm::clamp(local, -box.halfExtents, box.halfExtents);
  glm::vec2 delta = local - closest;
  const float distSq = glm::dot(delta, delta);

  if (distSq > circle.radius * circle.radius)
    return {};

  Collision2D c;
  c.hit = true;

  if (distSq > 0.000001f) {
    const float dist = std::sqrt(distSq);
    glm::vec2 nFromBox = delta / dist;
    c.normal = boxIsA ? nFromBox : -nFromBox;
    c.penetration = circle.radius - dist;
  } else {
    // Circle center is inside the box. Push it toward the closest face.
    const float dx = box.halfExtents.x - std::abs(local.x);
    const float dy = box.halfExtents.y - std::abs(local.y);
    glm::vec2 nFromBox;
    float depth;

    if (dx < dy) {
      nFromBox = glm::vec2(local.x >= 0.0f ? 1.0f : -1.0f, 0.0f);
      depth = circle.radius + dx;
    } else {
      nFromBox = glm::vec2(0.0f, local.y >= 0.0f ? 1.0f : -1.0f);
      depth = circle.radius + dy;
    }

    c.normal = boxIsA ? nFromBox : -nFromBox;
    c.penetration = depth;
  }

  return c;
}

static Collision2D Collide2D(const PhysicsBody2D &a, const PhysicsBody2D &b) {
  if (a.shape == PhysicsShape2D::Box && b.shape == PhysicsShape2D::Box)
    return CollideBoxBox2D(a, b);
  if (a.shape == PhysicsShape2D::Circle && b.shape == PhysicsShape2D::Circle)
    return CollideCircleCircle2D(a, b);
  if (a.shape == PhysicsShape2D::Box && b.shape == PhysicsShape2D::Circle)
    return CollideBoxCircle2D(a, b, true);
  return CollideBoxCircle2D(b, a, false);
}

static void SolveCollision2D(PhysicsObject2D &a, PhysicsObject2D &b,
                             const Collision2D &c) {
  if (!c.hit || a.body.isTrigger || b.body.isTrigger)
    return;

  const float invMassA = Physics2DInvMass(a.body);
  const float invMassB = Physics2DInvMass(b.body);
  const float invMassSum = invMassA + invMassB;

  if (invMassSum <= 0.0f)
    return;

  // Positional correction prevents bodies from slowly sinking into each other.
  const float slop = 0.001f;
  const float percent = 0.85f;
  const float correctionMagnitude =
      std::max(0.0f, c.penetration - slop) * percent / invMassSum;

  if (invMassA > 0.0f)
    a.body.position -= c.normal * correctionMagnitude * invMassA;
  if (invMassB > 0.0f)
    b.body.position += c.normal * correctionMagnitude * invMassB;

  const glm::vec2 relativeVelocity = b.body.velocity - a.body.velocity;
  const float velocityAlongNormal = glm::dot(relativeVelocity, c.normal);

  if (velocityAlongNormal > 0.0f)
    return;

  const float restitution =
      std::clamp(std::min(a.body.restitution, b.body.restitution), 0.0f, 1.0f);

  const float impulseMagnitude =
      -(1.0f + restitution) * velocityAlongNormal / invMassSum;

  const glm::vec2 impulse = impulseMagnitude * c.normal;

  if (invMassA > 0.0f)
    a.body.velocity -= impulse * invMassA;
  if (invMassB > 0.0f)
    b.body.velocity += impulse * invMassB;

  // Coulomb friction. Tangent velocity is reduced by a friction impulse
  // limited by the normal impulse.
  const glm::vec2 tangentVelocity =
      relativeVelocity - glm::dot(relativeVelocity, c.normal) * c.normal;
  const float tangentLengthSq = glm::dot(tangentVelocity, tangentVelocity);

  if (tangentLengthSq > 0.000001f) {
    const glm::vec2 tangent = tangentVelocity / std::sqrt(tangentLengthSq);
    float jt = -glm::dot(relativeVelocity, tangent) / invMassSum;
    const float friction =
        std::sqrt(std::max(0.0f, a.body.friction * b.body.friction));
    const float maxFriction = impulseMagnitude * friction;
    jt = std::clamp(jt, -maxFriction, maxFriction);

    const glm::vec2 frictionImpulse = jt * tangent;
    if (invMassA > 0.0f)
      a.body.velocity -= frictionImpulse * invMassA;
    if (invMassB > 0.0f)
      b.body.velocity += frictionImpulse * invMassB;
  }
}

static void SolveWorldBoundary2D(PhysicsObject2D &object,
                                 const glm::vec2 &worldMin,
                                 const glm::vec2 &worldMax) {
  if (!object.body.enabled || object.body.isKinematic)
    return;

  glm::vec2 minP, maxP;
  if (object.body.shape == PhysicsShape2D::Circle) {
    minP = object.body.position - glm::vec2(object.body.radius);
    maxP = object.body.position + glm::vec2(object.body.radius);
  } else {
    minP = object.body.position - object.body.halfExtents;
    maxP = object.body.position + object.body.halfExtents;
  }

  object.body.grounded = false;

  if (minP.x < worldMin.x) {
    object.body.position.x += worldMin.x - minP.x;
    if (object.body.velocity.x < 0.0f)
      object.body.velocity.x =
          -object.body.velocity.x * object.body.restitution;
  }
  if (maxP.x > worldMax.x) {
    object.body.position.x -= maxP.x - worldMax.x;
    if (object.body.velocity.x > 0.0f)
      object.body.velocity.x =
          -object.body.velocity.x * object.body.restitution;
  }
  if (minP.y < worldMin.y) {
    object.body.position.y += worldMin.y - minP.y;
    if (object.body.velocity.y < 0.0f)
      object.body.velocity.y =
          -object.body.velocity.y * object.body.restitution;
    object.body.grounded = std::abs(object.body.velocity.y) < 0.5f;
    if (object.body.grounded)
      object.body.velocity.y = 0.0f;

    const float frictionFactor =
        std::pow(std::clamp(object.body.friction, 0.0f, 1.0f), 1.0f / 120.0f);
    object.body.velocity.x *= frictionFactor;
  }
  if (maxP.y > worldMax.y) {
    object.body.position.y -= maxP.y - worldMax.y;
    if (object.body.velocity.y > 0.0f)
      object.body.velocity.y =
          -object.body.velocity.y * object.body.restitution;
  }
}

static void StepPhysics2D(std::vector<PhysicsObject2D> &objects, float dt) {
  for (auto &object : objects) {
    PhysicsBody2D &b = object.body;
    if (!b.enabled || b.isKinematic)
      continue;

    b.grounded = false;

    if (b.useGravity)
      b.force.y += b.mass * gPhysics2DGravity * b.gravityScale;

    const glm::vec2 acceleration = b.force / std::max(0.01f, b.mass);
    b.velocity += acceleration * dt;

    const float damping = std::max(0.0f, 1.0f - b.linearDamping * dt);
    b.velocity *= damping;
    b.position += b.velocity * dt;
  }

  const glm::vec2 worldMin(-12.0f, -7.0f);
  const glm::vec2 worldMax(12.0f, 7.0f);

  for (int iteration = 0; iteration < std::max(1, gPhysics2DSolverIterations);
       ++iteration) {
    for (size_t i = 0; i < objects.size(); ++i) {
      if (!objects[i].body.enabled)
        continue;

      SolveWorldBoundary2D(objects[i], worldMin, worldMax);

      for (size_t j = i + 1; j < objects.size(); ++j) {
        if (!objects[j].body.enabled)
          continue;

        const bool dynamicA = Physics2DInvMass(objects[i].body) > 0.0f;
        const bool dynamicB = Physics2DInvMass(objects[j].body) > 0.0f;
        if (!dynamicA && !dynamicB)
          continue;

        Collision2D collision = Collide2D(objects[i].body, objects[j].body);
        if (!collision.hit)
          continue;

        SolveCollision2D(objects[i], objects[j], collision);
      }
    }
  }

  ClearForces2D(objects);
}

static void UpdatePhysics2D(std::vector<PhysicsObject2D> &objects,
                            float deltaTime) {
  constexpr double fixedDt = 1.0 / 120.0;
  gPhysics2DAccumulator += std::clamp<double>(deltaTime, 0.0, 0.10);

  if (!gPhysics2DPlaying) {
    gPhysics2DAccumulator = 0.0;
    return;
  }

  int steps = 0;
  constexpr int maxStepsPerFrame = 12;
  while (gPhysics2DAccumulator >= fixedDt && steps < maxStepsPerFrame) {
    StepPhysics2D(objects, static_cast<float>(fixedDt));
    gPhysics2DAccumulator -= fixedDt;
    ++steps;
  }
}

static PhysicsObject2D MakePhysics2DBox(const char *name,
                                        const glm::vec2 &position,
                                        const glm::vec2 &halfExtents,
                                        bool kinematic = false) {
  PhysicsObject2D object;
  object.name = name;
  object.body.shape = PhysicsShape2D::Box;
  object.body.position = position;
  object.body.halfExtents = halfExtents;
  object.body.isKinematic = kinematic;
  RefreshPhysics2DMass(object.body);
  return object;
}

static PhysicsObject2D
MakePhysics2DCircle(const char *name, const glm::vec2 &position, float radius) {
  PhysicsObject2D object;
  object.name = name;
  object.body.shape = PhysicsShape2D::Circle;
  object.body.position = position;
  object.body.radius = std::max(0.05f, radius);
  RefreshPhysics2DMass(object.body);
  return object;
}

struct PhysicsBody {
  bool autoWeight = true;
  bool autoHitbox = true;
  bool useGravity = true;
  bool isKinematic = false;

  float density = 1.0f;
  float mass = 1.0f;
  float bounce = 0.35f;
  float friction = 0.78f;
  float gravityScale = 1.0f;
  float linearDamping = 0.04f;

  glm::vec3 velocity{0.0f};
  glm::vec3 force{0.0f};
  glm::vec3 hitboxMin{-1.0f, -1.0f, -1.0f};
  glm::vec3 hitboxMax{1.0f, 1.0f, 1.0f};
  bool grounded = false;
};

enum class SceneLightType : int { Directional = 0, Point = 1, Spot = 2 };
struct SceneLight {
  SceneLightType type = SceneLightType::Point;
  glm::vec3 color{1.0f, 0.92f, 0.78f};
  glm::vec3 direction{-0.4f, -1.0f, -0.3f};
  float intensity = 18.0f;
  float range = 24.0f;
  float innerAngle = 18.0f;
  float outerAngle = 28.0f;
  bool enabled = true;
};

struct SceneObject {
  std::string name;
  PrimitiveType primitive = PrimitiveType::Cube;

  Transform transform;
  Components components;
  PhysicsBody body;
  CameraComponent camera;
  SceneLight light;
  bool isCamera = false;

  // Parent/child relationship. Transform values remain world-space in the
  // editor; local offsets are captured when parenting and drive child motion.
  std::string parentName;
  glm::vec3 localPosition{0.0f};
  glm::vec3 localRotation{0.0f};
  glm::vec3 localScale{1.0f};
  bool hierarchyLocalInitialized = false;

  bool selected = false;
  bool visible = true;

  glm::vec3 color{0.75f, 0.78f, 0.85f};
  float metallic = 0.0f;
  float roughness = 0.55f;
  float ambientOcclusion = 1.0f;

  glm::vec3 localBoundsMin{-1.0f, -1.0f, -1.0f};
  glm::vec3 localBoundsMax{1.0f, 1.0f, 1.0f};
};

// Scene hierarchy helpers. Parent links use object names so scene snapshots,
// duplication and Play-mode restoration preserve relationships without raw
// pointers.
static int FindSceneObjectByName(const std::vector<SceneObject> &objects,
                                 const std::string &name) {
  for (int i = 0; i < static_cast<int>(objects.size()); ++i)
    if (objects[i].name == name)
      return i;
  return -1;
}

static bool WouldCreateHierarchyCycle(const std::vector<SceneObject> &objects,
                                      int child, int parent) {
  if (child < 0 || parent < 0 || child == parent)
    return true;
  int cursor = parent;
  for (size_t guard = 0; guard <= objects.size(); ++guard) {
    if (cursor == child)
      return true;
    cursor = FindSceneObjectByName(objects, objects[cursor].parentName);
    if (cursor < 0)
      return false;
  }
  return true;
}

static void CaptureHierarchyLocalTransform(std::vector<SceneObject> &objects,
                                           int childIndex) {
  if (childIndex < 0 || childIndex >= static_cast<int>(objects.size()))
    return;
  SceneObject &child = objects[childIndex];
  const int parentIndex = FindSceneObjectByName(objects, child.parentName);
  if (parentIndex < 0) {
    child.parentName.clear();
    child.hierarchyLocalInitialized = false;
    return;
  }
  const Transform &parent = objects[parentIndex].transform;
  const glm::quat parentRotation = glm::quat(glm::radians(parent.rotation));
  const glm::vec3 safeScale(
      std::abs(parent.scale.x) < 0.0001f ? 1.0f : parent.scale.x,
      std::abs(parent.scale.y) < 0.0001f ? 1.0f : parent.scale.y,
      std::abs(parent.scale.z) < 0.0001f ? 1.0f : parent.scale.z);
  child.localPosition = (glm::inverse(parentRotation) *
                         (child.transform.position - parent.position)) /
                        safeScale;
  child.localRotation = child.transform.rotation - parent.rotation;
  child.localScale = child.transform.scale / safeScale;
  child.hierarchyLocalInitialized = true;
}

static void ApplySceneHierarchy(std::vector<SceneObject> &objects) {
  // Multiple passes allow a child to inherit from a parent that is itself
  // parented.
  for (size_t pass = 0; pass < objects.size(); ++pass) {
    bool changed = false;
    for (int i = 0; i < static_cast<int>(objects.size()); ++i) {
      SceneObject &child = objects[i];
      if (child.parentName.empty())
        continue;
      const int parentIndex = FindSceneObjectByName(objects, child.parentName);
      if (parentIndex < 0 || parentIndex == i) {
        child.parentName.clear();
        continue;
      }
      if (!child.hierarchyLocalInitialized)
        CaptureHierarchyLocalTransform(objects, i);
      const Transform &parent = objects[parentIndex].transform;
      const glm::quat q = glm::quat(glm::radians(parent.rotation));
      child.transform.position =
          parent.position + q * (child.localPosition * parent.scale);
      child.transform.rotation = parent.rotation + child.localRotation;
      child.transform.scale = child.localScale * parent.scale;
      changed = true;
    }
    if (!changed)
      break;
  }
}

// Camera

struct EditorCamera {
  glm::vec3 position{0.0f, 3.0f, 8.0f};

  float yaw = -90.0f;
  float pitch = -15.0f;

  float moveSpeed = 6.0f;
  float mouseSensitivity = 0.12f;

  glm::vec3 Forward() const {
    glm::vec3 direction;

    direction.x = std::cos(glm::radians(yaw)) * std::cos(glm::radians(pitch));

    direction.y = std::sin(glm::radians(pitch));

    direction.z = std::sin(glm::radians(yaw)) * std::cos(glm::radians(pitch));

    return glm::normalize(direction);
  }

  glm::vec3 Right() const {
    return glm::normalize(glm::cross(Forward(), glm::vec3(0, 1, 0)));
  }

  glm::mat4 View() const {
    return glm::lookAt(position, position + Forward(), glm::vec3(0, 1, 0));
  }
};

// OpenGL shader

static const char *VertexShaderSource = R"GLSL(
#version 450 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec3 aColor;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

out vec3 vNormal;
out vec3 vWorldPosition;
out vec3 vColor;

void main()
{
    vec4 worldPosition = uModel * vec4(aPosition, 1.0);

    vWorldPosition = worldPosition.xyz;

    vNormal =
        mat3(transpose(inverse(uModel))) *
        aNormal;

    vColor = aColor;

    gl_Position =
        uProjection *
        uView *
        worldPosition;
}
)GLSL";

static const char *FragmentShaderSource = R"GLSL(
#version 450 core
in vec3 vNormal;
in vec3 vWorldPosition;
in vec3 vColor;
uniform vec3 uColor;
uniform vec3 uCameraPosition;
uniform float uHighlight;
uniform vec3 uSunDirection;
uniform vec3 uSunColor;
uniform float uSunStrength;
uniform vec3 uPointPosition;
uniform vec3 uPointColor;
uniform float uPointStrength;
uniform vec3 uSpotPosition;
uniform vec3 uSpotDirection;
uniform vec3 uSpotColor;
uniform float uSpotStrength;
uniform float uSpotRange;
uniform float uSpotInnerCos;
uniform float uSpotOuterCos;
uniform float uAmbientStrength;
uniform float uMetallic;
uniform float uRoughness;
uniform float uAO;
uniform float uExposure;
uniform float uGamma;
out vec4 FragColor;
const float PI = 3.14159265359;

float DistributionGGX(vec3 N, vec3 H, float roughness)
{
    float a = roughness * roughness;
    float a2 = a * a;
    float nh = max(dot(N, H), 0.0);
    float d = nh * nh * (a2 - 1.0) + 1.0;
    return a2 / max(PI * d * d, 0.0001);
}
float GeometrySchlickGGX(float nv, float roughness)
{
    float k = (roughness + 1.0);
    k = (k * k) / 8.0;
    return nv / max(nv * (1.0 - k) + k, 0.0001);
}
vec3 FresnelSchlick(float cosTheta, vec3 F0)
{
    return F0 + (1.0 - F0) * pow(1.0 - clamp(cosTheta, 0.0, 1.0), 5.0);
}
vec3 FresnelRoughness(float cosTheta, vec3 F0, float roughness)
{
    return F0 + (max(vec3(1.0 - roughness), F0) - F0) *
           pow(1.0 - clamp(cosTheta, 0.0, 1.0), 5.0);
}

// Procedural environment radiance shared with the procedural skybox.
// This is a lightweight environment approximation, not a loaded HDR cubemap.
vec3 EnvironmentRadiance(vec3 direction, float roughness)
{
    float h = clamp(direction.y * 0.5 + 0.5, 0.0, 1.0);
    vec3 horizon = vec3(0.30, 0.48, 0.70);
    vec3 zenith = vec3(0.025, 0.07, 0.16);
    vec3 sky = mix(horizon, zenith, smoothstep(0.0, 0.85, h));
    vec3 sunDirection = normalize(vec3(-0.45, 0.55, -0.70));
    float sun = pow(max(dot(direction, sunDirection), 0.0), mix(900.0, 5.0, roughness));
    sky += vec3(1.0, 0.78, 0.52) * sun * (1.0 - roughness * 0.75);
    vec3 ground = vec3(0.10, 0.095, 0.085);
    return mix(ground, sky, smoothstep(-0.18, 0.12, direction.y));
}

vec3 DirectBRDF(vec3 N, vec3 V, vec3 L, vec3 radiance,
                vec3 albedo, float metallic, float roughness)
{
    float nl = max(dot(N, L), 0.0);
    float nv = max(dot(N, V), 0.001);
    if (nl <= 0.0) return vec3(0.0);
    vec3 H = normalize(V + L);
    vec3 F0 = mix(vec3(0.04), albedo, metallic);
    vec3 F = FresnelSchlick(max(dot(H, V), 0.0), F0);
    float D = DistributionGGX(N, H, roughness);
    float G = GeometrySchlickGGX(nv, roughness) * GeometrySchlickGGX(nl, roughness);
    vec3 specular = (D * G * F) / max(4.0 * nv * nl, 0.001);
    vec3 kd = (vec3(1.0) - F) * (1.0 - metallic);
    return (kd * albedo / PI + specular) * radiance * nl;
}

void main()
{
    vec3 N = normalize(vNormal);
    vec3 V = normalize(uCameraPosition - vWorldPosition);
    vec3 albedo = mix(uColor * vColor, vec3(1.0), clamp(uHighlight, 0.0, 1.0) * 0.25);
    float metallic = clamp(uMetallic, 0.0, 1.0);
    float roughness = clamp(uRoughness, 0.045, 1.0);
    float ao = clamp(uAO, 0.0, 1.0);
    float nv = max(dot(N, V), 0.0);
    vec3 F0 = mix(vec3(0.04), albedo, metallic);

    vec3 sunL = normalize(uSunDirection);
    vec3 direct = DirectBRDF(N, V, sunL, uSunColor * uSunStrength,
                             albedo, metallic, roughness);
    vec3 pointDelta = uPointPosition - vWorldPosition;
    float pointD2 = max(dot(pointDelta, pointDelta), 0.05);
    vec3 pointL = normalize(pointDelta);
    vec3 pointRadiance = uPointColor * (uPointStrength / (pointD2 + 1.0));
    direct += DirectBRDF(N, V, pointL, pointRadiance, albedo, metallic, roughness);

    vec3 spotDelta = uSpotPosition - vWorldPosition;
    float spotDistance = length(spotDelta);
    vec3 spotL = spotDistance > 0.0001 ? spotDelta / spotDistance : vec3(0.0, 1.0, 0.0);
    float coneCos = dot(normalize(-spotDelta), normalize(uSpotDirection));
    float cone = clamp((coneCos - uSpotOuterCos) / max(uSpotInnerCos - uSpotOuterCos, 0.0001), 0.0, 1.0);
    float rangeFade = clamp(1.0 - spotDistance / max(uSpotRange, 0.001), 0.0, 1.0);
    vec3 spotRadiance = uSpotColor * (uSpotStrength * cone * rangeFade * rangeFade / (spotDistance * spotDistance + 1.0));
    direct += DirectBRDF(N, V, spotL, spotRadiance, albedo, metallic, roughness);

    // Split-sum style ambient approximation: diffuse irradiance from the
    // procedural environment and roughness-aware reflected environment light.
    vec3 irradiance = EnvironmentRadiance(N, 1.0) * 1.35;
    vec3 R = reflect(-V, N);
    vec3 prefilteredEnvironment = EnvironmentRadiance(R, roughness);
    vec3 F = FresnelRoughness(nv, F0, roughness);
    vec3 kd = (vec3(1.0) - F) * (1.0 - metallic);
    // Compact analytic BRDF integration approximation (A/B terms).
    float brdfA = 1.0 - 0.5 * roughness;
    float brdfB = 0.04 * roughness;
    vec3 specularIBL = prefilteredEnvironment * (F * brdfA + brdfB);
    vec3 diffuseIBL = irradiance * albedo * kd / PI;
    vec3 ambient = (diffuseIBL + specularIBL) * ao * uAmbientStrength;

    vec3 color = max(ambient + direct, vec3(0.0));
    color *= max(uExposure, 0.001);
    // ACES fitted tone mapping keeps bright highlights from clipping harshly.
    color = clamp((color * (2.51 * color + 0.03)) /
                  (color * (2.43 * color + 0.59) + 0.14), 0.0, 1.0);
    color = pow(color, vec3(1.0 / max(uGamma, 0.1)));
    FragColor = vec4(color, 1.0);
}
)GLSL";

// Lightweight line shader used by editor transform gizmos.
static const char *GizmoVertexShaderSource = R"GLSL(
#version 450 core
layout(location = 0) in vec3 aPosition;
uniform mat4 uView;
uniform mat4 uProjection;
void main()
{
    gl_Position = uProjection * uView * vec4(aPosition, 1.0);
}
)GLSL";

static const char *GizmoFragmentShaderSource = R"GLSL(
#version 450 core
uniform vec3 uColor;
out vec4 FragColor;
void main()
{
    FragColor = vec4(uColor, 1.0);
}
)GLSL";

// Procedural skybox. This avoids requiring external cubemap textures while
// still giving the editor a proper sky background.
static const char *SkyboxVertexShaderSource = R"GLSL(
#version 450 core
out vec2 vUV;
void main()
{
    vec2 positions[3] = vec2[3](
        vec2(-1.0, -1.0),
        vec2( 3.0, -1.0),
        vec2(-1.0,  3.0)
    );
    vec2 p = positions[gl_VertexID];
    vUV = p * 0.5 + 0.5;
    gl_Position = vec4(p, 0.999, 1.0);
}
)GLSL";

static const char *SkyboxFragmentShaderSource = R"GLSL(
#version 450 core
in vec2 vUV;
out vec4 FragColor;

uniform mat4 uInvView;
uniform mat4 uInvProjection;

uniform float uTime;

void main()
{
    // Reconstruct a ray from the current pixel. This makes the sky
    // rotate with the editor camera while ignoring camera translation.
    vec2 ndc = vUV * 2.0 - 1.0;

    vec4 clip = vec4(ndc, 1.0, 1.0);
    vec4 viewRay = uInvProjection * clip;
    viewRay /= max(viewRay.w, 0.0001);

    vec3 ray = normalize(
        mat3(uInvView) * normalize(viewRay.xyz)
    );

    float horizonAmount = clamp(ray.y * 0.5 + 0.5, 0.0, 1.0);

    vec3 horizon = vec3(0.30, 0.48, 0.70);
    vec3 zenith  = vec3(0.025, 0.07, 0.16);

    // Keep the horizon bright and the upper sky deep.
    float skyBlend = smoothstep(0.0, 0.85, horizonAmount);
    vec3 sky = mix(horizon, zenith, skyBlend);

    // Warm sunlight near the horizon.
    vec3 sunDirection = normalize(vec3(-0.45, 0.55, -0.70));
    float sunDot = max(dot(ray, sunDirection), 0.0);

    float sunDisc = smoothstep(0.9990, 0.9998, sunDot);
    float sunGlow = pow(sunDot, 64.0);

    sky += vec3(1.0, 0.72, 0.36) * sunDisc * 1.2;
    sky += vec3(1.0, 0.55, 0.25) * sunGlow * 0.22;

    // Very subtle moving high-altitude haze.
    float haze = 0.5 + 0.5 * sin(ray.x * 3.0 + ray.z * 2.0 + uTime * 0.015);
    haze *= smoothstep(0.0, 0.35, ray.y);
    sky += vec3(0.035, 0.045, 0.055) * haze * 0.08;

    FragColor = vec4(sky, 1.0);
}
)GLSL";

void FocusCameraOnObject(EditorCamera &camera, const SceneObject &object) {
  // Put the camera a little distance away from the object.
  camera.position = object.transform.position + glm::vec3(0.0f, 2.0f, 5.0f);

  // Calculate the direction from the camera to the object.
  glm::vec3 direction = object.transform.position - camera.position;

  direction = glm::normalize(direction);

  // Convert the direction into yaw and pitch.
  camera.yaw = glm::degrees(std::atan2(direction.z, direction.x));

  camera.pitch = glm::degrees(std::asin(direction.y));

  // Keep pitch inside a sensible camera range.
  camera.pitch = std::clamp(camera.pitch, -89.0f, 89.0f);
}

static GLuint CompileShader(GLenum type, const char *source) {
  GLuint shader = glCreateShader(type);

  glShaderSource(shader, 1, &source, nullptr);

  glCompileShader(shader);

  GLint success = 0;

  glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

  if (!success) {
    char log[2048]{};

    glGetShaderInfoLog(shader, sizeof(log), nullptr, log);

    std::fprintf(stderr, "Shader compilation failed:\n%s\n", log);
  }

  return shader;
}

static GLuint CreateShaderProgram() {
  GLuint vertex = CompileShader(GL_VERTEX_SHADER, VertexShaderSource);

  GLuint fragment = CompileShader(GL_FRAGMENT_SHADER, FragmentShaderSource);

  GLuint program = glCreateProgram();

  glAttachShader(program, vertex);
  glAttachShader(program, fragment);

  glLinkProgram(program);

  GLint success = 0;

  glGetProgramiv(program, GL_LINK_STATUS, &success);

  if (!success) {
    char log[2048]{};

    glGetProgramInfoLog(program, sizeof(log), nullptr, log);

    std::fprintf(stderr, "Shader linking failed:\n%s\n", log);
  }

  glDeleteShader(vertex);
  glDeleteShader(fragment);

  return program;
}

// Primitive meshes

struct MeshVertex {
  glm::vec3 position;
  glm::vec3 normal;
  glm::vec3 color{1.0f, 1.0f, 1.0f};
};

struct MeshGPU {
  GLuint vao = 0;
  GLuint vbo = 0;
  GLuint ebo = 0;
  GLsizei indexCount = 0;

  void Create(const std::vector<MeshVertex> &vertices,
              const std::vector<unsigned int> &indices) {
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER,
                 static_cast<GLsizeiptr>(vertices.size() * sizeof(MeshVertex)),
                 vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 static_cast<GLsizeiptr>(indices.size() * sizeof(unsigned int)),
                 indices.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(MeshVertex),
                          reinterpret_cast<void *>(0));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(MeshVertex),
                          reinterpret_cast<void *>(sizeof(glm::vec3)));

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(MeshVertex),
                          reinterpret_cast<void *>(sizeof(glm::vec3) * 2));

    indexCount = static_cast<GLsizei>(indices.size());
    glBindVertexArray(0);
  }

  void Draw() const {
    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
  }

  void Destroy() {
    if (ebo)
      glDeleteBuffers(1, &ebo);
    if (vbo)
      glDeleteBuffers(1, &vbo);
    if (vao)
      glDeleteVertexArrays(1, &vao);
    vao = vbo = ebo = 0;
    indexCount = 0;
  }
};

// Infinite World + Biomes

struct BiomeDefinition {
  std::string name;

  // A random color is chosen inside this RGB range for every biome region.
  glm::vec3 colorMin{0.20f, 0.45f, 0.08f};
  glm::vec3 colorMax{0.45f, 0.80f, 0.20f};

  // Each biome region is represented by a generated circle with a
  // deterministic radius inside this range.
  float sizeMin = 80.0f;
  float sizeMax = 180.0f;

  // Temporary procedural-object spacing. These become asset spawn rules
  // once the engine has an asset importing system.
  float objectMinDistance = 5.0f;
  float objectMaxDistance = 16.0f;
  int minObjectsPerChunk = 8;
  int maxObjectsPerChunk = 24;
  std::string spawnableObjectTypes = "Tree, Rock, Grass";
  std::string nonSpawnableObjectTypes;
};

struct InfiniteWorldSettings {
  bool enabled = true;

  float chunkWidth = 32.0f;
  float chunkLength = 32.0f;
  int chunkResolution = 33;
  int viewDistance = 4;

  float startingHeight = 0.0f;
  float heightRange = 8.0f;
  float minimumHeight = -16.0f;
  float maximumHeight = 16.0f;
  // Spacing between the custom algorithm's global height samples.
  float pointSpacing = 1.0f;
  // Output contrast restores visible relief after the L and boundary averages.
  float terrainRelief = 3.0f;
  // Maximum visible height change between adjacent algorithm samples.
  float maximumStepHeight = 1.2f;

  float biomeTransition = 0.25f;

  unsigned int seed = std::random_device{}();
};

struct WorldObjectInstance {
  // Placeholder for the future asset reference.
  // For now every generated world object is simply a cube.
  glm::vec3 position{0.0f};
  glm::vec3 scale{0.65f};
  glm::vec3 color{1.0f};
  float rotationY = 0.0f;
  int biomeIndex = 0;
  std::string objectType = "Tree";
};

struct WorldTerrainChunk {
  int chunkX = 0;
  int chunkZ = 0;

  glm::vec3 worldOrigin{0.0f};
  glm::vec3 boundsMin{0.0f};
  glm::vec3 boundsMax{0.0f};

  int resolution = 0;
  float spacing = 1.0f;

  std::vector<glm::vec3> positions;
  MeshGPU mesh;

  void Destroy() {
    mesh.Destroy();
    positions.clear();
  }
};

static std::vector<WorldTerrainChunk> gWorldChunks;
static std::vector<WorldObjectInstance> gWorldObjects;
static std::unordered_map<long long, std::vector<size_t>> gWorldObjectGrid;
static float gWorldObjectGridCellSize = 5.0f;
static InfiniteWorldSettings gWorldSettings;
static std::vector<BiomeDefinition> gBiomes;
static int gWorldCenterChunkX = std::numeric_limits<int>::min();
static int gWorldCenterChunkZ = std::numeric_limits<int>::min();
static bool gWorldNeedsRebuild = true;

static uint32_t MixHash(uint32_t x) {
  x ^= x >> 16;
  x *= 0x7feb352dU;
  x ^= x >> 15;
  x *= 0x846ca68bU;
  x ^= x >> 16;
  return x;
}

static uint32_t Hash2D(int x, int z, unsigned int seed, unsigned int salt = 0) {
  uint32_t h = static_cast<uint32_t>(x) * 0x8da6b343U;
  h ^= static_cast<uint32_t>(z) * 0xd8163841U;
  h ^= seed * 0xcb1ab31fU;
  h ^= salt * 0x9e3779b9U;
  return MixHash(h);
}

static float Hash01(int x, int z, unsigned int seed, unsigned int salt = 0) {
  return static_cast<float>(Hash2D(x, z, seed, salt)) /
         static_cast<float>(std::numeric_limits<uint32_t>::max());
}

static float SmoothNoiseFade(float t) {
  // Quintic fade gives much smoother terrain than plain linear blending.
  return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
}

static uint64_t TerrainPointKey(int x, int z) {
  return (static_cast<uint64_t>(static_cast<uint32_t>(x)) << 32) |
         static_cast<uint32_t>(z);
}

static std::unordered_map<uint64_t, float> gDirectionalTerrainPoints;
static int gDirectionalTerrainRadius = -1;
static unsigned int gDirectionalTerrainSeed = 0;
static float gDirectionalTerrainRange = -1.0f;
static float gDirectionalTerrainStart = 0.0f;
static float gDirectionalTerrainStepLimit = -1.0f;
static float gDirectionalTerrainRelief = -1.0f;

static float RoundTerrainHeight1(float value) {
  return std::round(value * 10.0f) * 0.1f;
}

static float DirectionalPoint(int x, int z) {
  const auto it = gDirectionalTerrainPoints.find(TerrainPointKey(x, z));
  return it == gDirectionalTerrainPoints.end() ? gWorldSettings.startingHeight
                                               : it->second;
}

static void SetDirectionalPoint(int x, int z, float height) {
  gDirectionalTerrainPoints[TerrainPointKey(x, z)] = height;
}

static float NPRTRandomStep(int x, int z, unsigned int salt) {
  const float random01 = Hash01(x, z, gWorldSettings.seed, salt);
  // Keep the NPRT random walk from producing near-vertical one-sample jumps.
  // The later relief multiplier restores the overall height variation without
  // allowing any single generated step to exceed the configured limit.
  const float relief = std::max(gWorldSettings.terrainRelief, 0.01f);
  const float safeRange = std::min(gWorldSettings.heightRange,
                                   gWorldSettings.maximumStepHeight / relief);
  return (random01 * 2.0f - 1.0f) * safeRange;
}

static void EnsureDirectionalTerrainRadius(int requestedRadius) {
  requestedRadius = std::max(requestedRadius, 0);
  const bool settingsChanged =
      gDirectionalTerrainSeed != gWorldSettings.seed ||
      std::abs(gDirectionalTerrainRange - gWorldSettings.heightRange) >
          0.00001f ||
      std::abs(gDirectionalTerrainStart - gWorldSettings.startingHeight) >
          0.00001f ||
      std::abs(gDirectionalTerrainStepLimit -
               gWorldSettings.maximumStepHeight) > 0.00001f ||
      std::abs(gDirectionalTerrainRelief - gWorldSettings.terrainRelief) >
          0.00001f;

  if (settingsChanged) {
    gDirectionalTerrainPoints.clear();
    gDirectionalTerrainRadius = -1;
    gDirectionalTerrainSeed = gWorldSettings.seed;
    gDirectionalTerrainRange = gWorldSettings.heightRange;
    gDirectionalTerrainStart = gWorldSettings.startingHeight;
    gDirectionalTerrainStepLimit = gWorldSettings.maximumStepHeight;
    gDirectionalTerrainRelief = gWorldSettings.terrainRelief;
  }

  if (gDirectionalTerrainRadius < 0) {
    SetDirectionalPoint(0, 0,
                        RoundTerrainHeight1(gWorldSettings.startingHeight));
    gDirectionalTerrainRadius = 0;
  }

  for (int radius = gDirectionalTerrainRadius + 1; radius <= requestedRadius;
       ++radius) {
    // STAGE 1: NPRT cross. Each arm advances from its previous point.
    const float east = RoundTerrainHeight1(DirectionalPoint(radius - 1, 0) +
                                           NPRTRandomStep(radius, 0, 0xA11u));
    const float west = RoundTerrainHeight1(DirectionalPoint(-(radius - 1), 0) +
                                           NPRTRandomStep(-radius, 0, 0xA12u));
    const float north = RoundTerrainHeight1(DirectionalPoint(0, radius - 1) +
                                            NPRTRandomStep(0, radius, 0xA13u));
    const float south = RoundTerrainHeight1(DirectionalPoint(0, -(radius - 1)) +
                                            NPRTRandomStep(0, -radius, 0xA14u));
    SetDirectionalPoint(radius, 0, east);
    SetDirectionalPoint(-radius, 0, west);
    SetDirectionalPoint(0, radius, north);
    SetDirectionalPoint(0, -radius, south);

    // STAGE 2: Fill the four quadrants. In each quadrant the L is rotated or
    // mirrored. For p, a=(i-1,j-1), b=(i,j-1), c=(i-1,j).
    for (int sx : {-1, 1}) {
      for (int sz : {-1, 1}) {
        for (int i = 1; i <= radius; ++i) {
          for (int j = 1; j <= radius; ++j) {
            if (std::max(i, j) != radius)
              continue;
            const float a = DirectionalPoint(sx * (i - 1), sz * (j - 1));
            const float b = DirectionalPoint(sx * i, sz * (j - 1));
            const float c = DirectionalPoint(sx * (i - 1), sz * j);
            SetDirectionalPoint(sx * i, sz * j, (a + b + c) / 3.0f);
          }
        }
      }
    }

    // STAGE 3: Boundary influence. New perimeter points (except the four
    // NPRT axis points) average the three closest points on the corresponding
    // side of the previous square boundary. Sampling is restricted to that
    // same side, never across the square's interior.
    for (int sx : {-1, 1}) {
      for (int sz : {-1, 1}) {
        for (int t = 1; t < radius; ++t) {
          // Vertical side x=+/-radius, with three neighbours on x=+/- (r-1).
          const int sideX = sx * (radius - 1);
          const int sideZ = sz * t;
          const float verticalMean =
              (DirectionalPoint(sideX, sz * std::max(0, t - 1)) +
               DirectionalPoint(sideX, sz * t) +
               DirectionalPoint(sideX, sz * std::min(radius - 1, t + 1))) /
              3.0f;
          SetDirectionalPoint(sx * radius, sz * t, verticalMean);

          // Horizontal side z=+/-radius, with three neighbours on z=+/- (r-1).
          const int sideZ2 = sz * (radius - 1);
          const int sideX2 = sx * t;
          const float horizontalMean =
              (DirectionalPoint(sx * std::max(0, t - 1), sideZ2) +
               DirectionalPoint(sx * t, sideZ2) +
               DirectionalPoint(sx * std::min(radius - 1, t + 1), sideZ2)) /
              3.0f;
          SetDirectionalPoint(sx * t, sz * radius, horizontalMean);
        }
      }
    }

    gDirectionalTerrainRadius = radius;
  }
}

static float GetProceduralTerrainHeight(float worldX, float worldZ) {
  const float pointSpacing = std::max(gWorldSettings.pointSpacing, 0.05f);
  const float gridX = worldX / pointSpacing;
  const float gridZ = worldZ / pointSpacing;
  const int x0 = static_cast<int>(std::floor(gridX));
  const int z0 = static_cast<int>(std::floor(gridZ));
  const int x1 = x0 + 1;
  const int z1 = z0 + 1;

  const int requiredRadius = std::max(std::max(std::abs(x0), std::abs(x1)),
                                      std::max(std::abs(z0), std::abs(z1)));
  EnsureDirectionalTerrainRadius(requiredRadius);

  // Smooth interpolation between the generated lattice points. The lattice
  // itself is generated only by NPRT, L influence, and boundary influence.
  const float tx = SmoothNoiseFade(gridX - static_cast<float>(x0));
  const float tz = SmoothNoiseFade(gridZ - static_cast<float>(z0));
  const float h00 = DirectionalPoint(x0, z0);
  const float h10 = DirectionalPoint(x1, z0);
  const float h01 = DirectionalPoint(x0, z1);
  const float h11 = DirectionalPoint(x1, z1);
  const float h0 = glm::mix(h00, h10, tx);
  const float h1 = glm::mix(h01, h11, tx);
  // The algorithm's three-point means naturally soften distant regions.
  // Apply a controllable relief gain around the world origin height so those
  // features remain visible. NPRT step limiting above keeps the result sane.
  const float averagedHeight = glm::mix(h0, h1, tz);
  const float relievedHeight =
      gWorldSettings.startingHeight +
      (averagedHeight - gWorldSettings.startingHeight) *
          std::max(gWorldSettings.terrainRelief, 0.0f);
  return std::clamp(relievedHeight, gWorldSettings.minimumHeight,
                    gWorldSettings.maximumHeight);
}

// Editable terrain data is stored in a world-space 1m grid. Missing cells
// remain procedural, so sculpting never destroys the infinite-world generator.
struct TerrainCellEdit {
  float heightDelta = 0.0f;
  bool painted = false;
  glm::vec3 paintColor{1.0f};
};
struct TerrainCellState {
  bool exists = false;
  TerrainCellEdit value;
};
struct TerrainEditChange {
  long long key = 0;
  TerrainCellState before, after;
};
static std::unordered_map<long long, TerrainCellEdit> gTerrainEdits;
static std::vector<std::vector<TerrainEditChange>> gTerrainUndo, gTerrainRedo;
static bool gTerrainBrushEnabled = false;
static int gTerrainBrushMode = 0; // 0 raise, 1 lower, 2 smooth, 3 paint
static float gTerrainBrushRadius = 5.0f;
static float gTerrainBrushStrength = 1.0f;
static glm::vec3 gTerrainBrushColor{0.18f, 0.48f, 0.12f};
static glm::vec3 gTerrainLastBrushPoint{1.0e20f};

static long long TerrainCellKey(int x, int z) {
  const uint64_t hi = static_cast<uint64_t>(static_cast<uint32_t>(x)) << 32;
  return static_cast<long long>(hi | static_cast<uint32_t>(z));
}
static TerrainCellState GetTerrainCellState(long long key) {
  auto it = gTerrainEdits.find(key);
  if (it == gTerrainEdits.end())
    return {};
  return {true, it->second};
}
static float GetTerrainEditDelta(float x, float z) {
  const float gx = std::floor(x), gz = std::floor(z);
  const int x0 = static_cast<int>(gx), z0 = static_cast<int>(gz);
  const float tx = x - gx, tz = z - gz;
  auto value = [](int ix, int iz) {
    auto it = gTerrainEdits.find(TerrainCellKey(ix, iz));
    return it == gTerrainEdits.end() ? 0.0f : it->second.heightDelta;
  };
  return glm::mix(glm::mix(value(x0, z0), value(x0 + 1, z0), tx),
                  glm::mix(value(x0, z0 + 1), value(x0 + 1, z0 + 1), tx), tz);
}
static float GetWorldTerrainHeight(float worldX, float worldZ) {
  return GetProceduralTerrainHeight(worldX, worldZ) +
         GetTerrainEditDelta(worldX, worldZ);
}
static glm::vec3 GetTerrainPaintColor(float worldX, float worldZ,
                                      const glm::vec3 &fallback) {
  const int x = static_cast<int>(std::round(worldX));
  const int z = static_cast<int>(std::round(worldZ));
  auto it = gTerrainEdits.find(TerrainCellKey(x, z));
  return it != gTerrainEdits.end() && it->second.painted ? it->second.paintColor
                                                         : fallback;
}

static float GetBiomeGridSpacing() {
  float largest = 64.0f;

  for (const BiomeDefinition &biome : gBiomes)
    largest = std::max(largest, std::max(biome.sizeMin, biome.sizeMax));

  return std::max(32.0f, largest * 0.90f);
}

struct BiomeSample {
  int primary = 0;
  int secondary = 0;
  float blend = 0.0f;
  glm::vec3 color{1.0f};
};

struct GeneratedBiomeRegion {
  int biomeIndex = 0;
  glm::vec2 center{0.0f};
  float radius = 100.0f;
  glm::vec3 color{1.0f};
};

static GeneratedBiomeRegion MakeBiomeRegion(int gx, int gz) {
  GeneratedBiomeRegion region;

  if (gBiomes.empty())
    gBiomes.push_back({"Biome",
                       {0.3f, 0.4f, 0.3f},
                       {0.5f, 0.6f, 0.5f},
                       80.0f,
                       160.0f,
                       5.0f,
                       16.0f});

  region.biomeIndex =
      static_cast<int>(Hash2D(gx, gz, gWorldSettings.seed, 0xB10E5u) %
                       static_cast<uint32_t>(gBiomes.size()));

  const BiomeDefinition &biome = gBiomes[region.biomeIndex];
  const float spacing = GetBiomeGridSpacing();

  const float jitterX =
      (Hash01(gx, gz, gWorldSettings.seed, 0x101u) - 0.5f) * spacing * 0.55f;
  const float jitterZ =
      (Hash01(gx, gz, gWorldSettings.seed, 0x202u) - 0.5f) * spacing * 0.55f;

  region.center = glm::vec2(static_cast<float>(gx) * spacing + jitterX,
                            static_cast<float>(gz) * spacing + jitterZ);

  const float radiusT = Hash01(gx, gz, gWorldSettings.seed, 0x303u);
  region.radius = glm::mix(biome.sizeMin, biome.sizeMax, radiusT);

  const glm::vec3 randomColor =
      glm::vec3(Hash01(gx, gz, gWorldSettings.seed, 0x401u),
                Hash01(gx, gz, gWorldSettings.seed, 0x402u),
                Hash01(gx, gz, gWorldSettings.seed, 0x403u));

  region.color =
      biome.colorMin + (biome.colorMax - biome.colorMin) * randomColor;

  return region;
}

static BiomeSample GetBiomeSample(float worldX, float worldZ) {
  BiomeSample sample;

  if (gBiomes.empty())
    return {0, 0, 0.0f, glm::vec3(0.3f, 0.5f, 0.2f)};

  const float spacing = GetBiomeGridSpacing();
  const int baseX = static_cast<int>(std::floor(worldX / spacing));
  const int baseZ = static_cast<int>(std::floor(worldZ / spacing));

  GeneratedBiomeRegion best;
  GeneratedBiomeRegion second;
  float bestScore = 1.0e30f;
  float secondScore = 1.0e30f;

  // Circles from neighboring biome cells compete using normalized distance
  // (distance / radius). This makes the user-defined size range actually
  // affect the shape of each region while remaining infinite and seamless.
  for (int gz = baseZ - 2; gz <= baseZ + 2; ++gz) {
    for (int gx = baseX - 2; gx <= baseX + 2; ++gx) {
      const GeneratedBiomeRegion region = MakeBiomeRegion(gx, gz);
      const glm::vec2 p(worldX, worldZ);
      const float distance = glm::length(p - region.center);
      const float radius = std::max(region.radius, 1.0f);
      const float score = distance / radius;

      if (score < bestScore) {
        second = best;
        secondScore = bestScore;
        best = region;
        bestScore = score;
      } else if (score < secondScore) {
        second = region;
        secondScore = score;
      }
    }
  }

  sample.primary = best.biomeIndex;
  sample.secondary = second.biomeIndex;

  // At the boundary where the two circles compete almost equally, blend in
  // up to 25% of the neighboring biome. Deep inside a region the blend is 0.
  const float scoreGap = std::max(0.0f, secondScore - bestScore);
  const float boundary =
      1.0f - ClampF(scoreGap / std::max(gWorldSettings.biomeTransition, 0.001f),
                    0.0f, 1.0f);
  sample.blend = 0.25f * boundary;

  sample.color = glm::mix(best.color, second.color, sample.blend);

  return {sample.primary, sample.secondary, sample.blend, sample.color};
}

struct FrustumPlane {
  glm::vec3 normal{0.0f, 1.0f, 0.0f};
  float d = 0.0f;
};

struct ViewFrustum {
  FrustumPlane planes[6];
};

static FrustumPlane NormalizePlane(const glm::vec4 &p) {
  const float len = glm::length(glm::vec3(p));
  if (len < 0.000001f)
    return {};

  return {glm::vec3(p) / len, p.w / len};
}

static ViewFrustum ExtractFrustum(const glm::mat4 &viewProjection) {
  ViewFrustum f;

  // GLM is column-major, hence the explicit [column][row] indexing below.
  f.planes[0] =
      NormalizePlane(glm::vec4(viewProjection[0][3] + viewProjection[0][0],
                               viewProjection[1][3] + viewProjection[1][0],
                               viewProjection[2][3] + viewProjection[2][0],
                               viewProjection[3][3] + viewProjection[3][0]));

  f.planes[1] =
      NormalizePlane(glm::vec4(viewProjection[0][3] - viewProjection[0][0],
                               viewProjection[1][3] - viewProjection[1][0],
                               viewProjection[2][3] - viewProjection[2][0],
                               viewProjection[3][3] - viewProjection[3][0]));

  f.planes[2] =
      NormalizePlane(glm::vec4(viewProjection[0][3] + viewProjection[0][1],
                               viewProjection[1][3] + viewProjection[1][1],
                               viewProjection[2][3] + viewProjection[2][1],
                               viewProjection[3][3] + viewProjection[3][1]));

  f.planes[3] =
      NormalizePlane(glm::vec4(viewProjection[0][3] - viewProjection[0][1],
                               viewProjection[1][3] - viewProjection[1][1],
                               viewProjection[2][3] - viewProjection[2][1],
                               viewProjection[3][3] - viewProjection[3][1]));

  f.planes[4] =
      NormalizePlane(glm::vec4(viewProjection[0][3] + viewProjection[0][2],
                               viewProjection[1][3] + viewProjection[1][2],
                               viewProjection[2][3] + viewProjection[2][2],
                               viewProjection[3][3] + viewProjection[3][2]));

  f.planes[5] =
      NormalizePlane(glm::vec4(viewProjection[0][3] - viewProjection[0][2],
                               viewProjection[1][3] - viewProjection[1][2],
                               viewProjection[2][3] - viewProjection[2][2],
                               viewProjection[3][3] - viewProjection[3][2]));

  return f;
}

static bool AABBInFrustum(const ViewFrustum &frustum,
                          const glm::vec3 &minBounds,
                          const glm::vec3 &maxBounds) {
  for (const FrustumPlane &plane : frustum.planes) {
    glm::vec3 positive = minBounds;

    if (plane.normal.x >= 0.0f)
      positive.x = maxBounds.x;
    if (plane.normal.y >= 0.0f)
      positive.y = maxBounds.y;
    if (plane.normal.z >= 0.0f)
      positive.z = maxBounds.z;

    if (glm::dot(plane.normal, positive) + plane.d < 0.0f)
      return false;
  }

  return true;
}

static void BuildWorldTerrainChunk(WorldTerrainChunk &chunk) {
  const int N = std::clamp(gWorldSettings.chunkResolution, 9, 129);
  const float chunkWidth = std::max(gWorldSettings.chunkWidth, 4.0f);
  const float chunkLength = std::max(gWorldSettings.chunkLength, 4.0f);
  const float spacingX = chunkWidth / static_cast<float>(N - 1);
  const float spacingZ = chunkLength / static_cast<float>(N - 1);

  chunk.resolution = N;
  chunk.spacing = (spacingX + spacingZ) * 0.5f;
  chunk.worldOrigin =
      glm::vec3(static_cast<float>(chunk.chunkX) * chunkWidth, 0.0f,
                static_cast<float>(chunk.chunkZ) * chunkLength);

  std::vector<MeshVertex> vertices;
  std::vector<unsigned int> indices;

  vertices.reserve(static_cast<size_t>(N) * static_cast<size_t>(N));
  indices.reserve(static_cast<size_t>(N - 1) * static_cast<size_t>(N - 1) * 6);

  chunk.positions.resize(static_cast<size_t>(N) * static_cast<size_t>(N));
  chunk.boundsMin = glm::vec3(1.0e30f);
  chunk.boundsMax = glm::vec3(-1.0e30f);

  auto Index = [N](int x, int z) -> unsigned int {
    return static_cast<unsigned int>(z * N + x);
  };

  for (int z = 0; z < N; ++z) {
    for (int x = 0; x < N; ++x) {
      const float localX = static_cast<float>(x) * spacingX;
      const float localZ = static_cast<float>(z) * spacingZ;
      const float worldX = chunk.worldOrigin.x + localX;
      const float worldZ = chunk.worldOrigin.z + localZ;
      const float worldY = GetWorldTerrainHeight(worldX, worldZ);

      const float sampleDistance = std::max(chunk.spacing, 0.05f);
      const float hL = GetWorldTerrainHeight(worldX - sampleDistance, worldZ);
      const float hR = GetWorldTerrainHeight(worldX + sampleDistance, worldZ);
      const float hD = GetWorldTerrainHeight(worldX, worldZ - sampleDistance);
      const float hU = GetWorldTerrainHeight(worldX, worldZ + sampleDistance);

      // dY/dX and dY/dZ from the same global height function guarantee
      // matching normals on both sides of chunk boundaries.
      const float dYdx = (hR - hL) / (2.0f * sampleDistance);
      const float dYdz = (hU - hD) / (2.0f * sampleDistance);
      const glm::vec3 normal = glm::normalize(glm::vec3(-dYdx, 1.0f, -dYdz));

      const BiomeSample biome = GetBiomeSample(worldX, worldZ);
      const glm::vec3 terrainColor =
          GetTerrainPaintColor(worldX, worldZ, biome.color);

      const glm::vec3 position(localX, worldY, localZ);
      vertices.push_back({position, normal, terrainColor});
      chunk.positions[static_cast<size_t>(z) * N + x] = position;

      chunk.boundsMin.x = std::min(chunk.boundsMin.x, worldX);
      chunk.boundsMin.y = std::min(chunk.boundsMin.y, worldY);
      chunk.boundsMin.z = std::min(chunk.boundsMin.z, worldZ);

      chunk.boundsMax.x = std::max(chunk.boundsMax.x, worldX);
      chunk.boundsMax.y = std::max(chunk.boundsMax.y, worldY);
      chunk.boundsMax.z = std::max(chunk.boundsMax.z, worldZ);
    }
  }

  for (int z = 0; z < N - 1; ++z) {
    for (int x = 0; x < N - 1; ++x) {
      const unsigned int a = Index(x, z);
      const unsigned int b = Index(x + 1, z);
      const unsigned int c = Index(x + 1, z + 1);
      const unsigned int d = Index(x, z + 1);

      // Upward-facing CCW triangles for GL_BACK culling.
      indices.push_back(a);
      indices.push_back(c);
      indices.push_back(b);

      indices.push_back(a);
      indices.push_back(d);
      indices.push_back(c);
    }
  }

  chunk.mesh.Destroy();
  chunk.mesh.Create(vertices, indices);
}

static void RebuildLoadedTerrain() {
  for (WorldTerrainChunk &chunk : gWorldChunks)
    BuildWorldTerrainChunk(chunk);
}
static void RestoreTerrainCommand(const std::vector<TerrainEditChange> &command,
                                  bool useAfter) {
  for (const TerrainEditChange &change : command) {
    const TerrainCellState &state = useAfter ? change.after : change.before;
    if (state.exists)
      gTerrainEdits[change.key] = state.value;
    else
      gTerrainEdits.erase(change.key);
  }
  RebuildLoadedTerrain();
}
static void TerrainUndo() {
  if (gTerrainUndo.empty())
    return;
  auto command = std::move(gTerrainUndo.back());
  gTerrainUndo.pop_back();
  RestoreTerrainCommand(command, false);
  gTerrainRedo.push_back(std::move(command));
}
static void TerrainRedo() {
  if (gTerrainRedo.empty())
    return;
  auto command = std::move(gTerrainRedo.back());
  gTerrainRedo.pop_back();
  RestoreTerrainCommand(command, true);
  gTerrainUndo.push_back(std::move(command));
}
static void ApplyTerrainBrush(const glm::vec3 &center) {
  const int radius =
      std::clamp(static_cast<int>(std::ceil(gTerrainBrushRadius)), 1, 64);
  std::vector<TerrainEditChange> command;
  command.reserve(static_cast<size_t>((radius * 2 + 1) * (radius * 2 + 1)));
  for (int z = -radius; z <= radius; ++z)
    for (int x = -radius; x <= radius; ++x) {
      const int cx = static_cast<int>(std::round(center.x)) + x;
      const int cz = static_cast<int>(std::round(center.z)) + z;
      const float distance = std::sqrt(static_cast<float>(x * x + z * z));
      if (distance > gTerrainBrushRadius)
        continue;
      const float t = 1.0f - distance / std::max(gTerrainBrushRadius, 0.1f);
      const float falloff = t * t * (3.0f - 2.0f * t);
      const long long key = TerrainCellKey(cx, cz);
      TerrainCellState before = GetTerrainCellState(key);
      TerrainCellEdit next = before.exists ? before.value : TerrainCellEdit{};
      const float amount = gTerrainBrushStrength * falloff * 0.18f;
      if (gTerrainBrushMode == 0)
        next.heightDelta += amount;
      else if (gTerrainBrushMode == 1)
        next.heightDelta -= amount;
      else if (gTerrainBrushMode == 2) {
        const float base = GetProceduralTerrainHeight(static_cast<float>(cx),
                                                      static_cast<float>(cz));
        const float neighbours = (GetWorldTerrainHeight(cx - 1.0f, cz) +
                                  GetWorldTerrainHeight(cx + 1.0f, cz) +
                                  GetWorldTerrainHeight(cx, cz - 1.0f) +
                                  GetWorldTerrainHeight(cx, cz + 1.0f)) *
                                 0.25f;
        const float current = base + next.heightDelta;
        next.heightDelta += (neighbours - current) * std::min(0.35f, amount);
      } else {
        next.painted = true;
        next.paintColor = gTerrainBrushColor;
      }
      TerrainCellState after{true, next};
      command.push_back({key, before, after});
      gTerrainEdits[key] = next;
    }
  if (!command.empty()) {
    gTerrainUndo.push_back(std::move(command));
    if (gTerrainUndo.size() > 64)
      gTerrainUndo.erase(gTerrainUndo.begin());
    gTerrainRedo.clear();
    RebuildLoadedTerrain();
  }
}

static long long WorldObjectCellKey(int cellX, int cellZ) {
  const uint64_t high = static_cast<uint64_t>(static_cast<uint32_t>(cellX))
                        << 32;
  const uint64_t low = static_cast<uint32_t>(cellZ);
  return static_cast<long long>(high | low);
}

static void AddWorldObject(const WorldObjectInstance &object) {
  const size_t index = gWorldObjects.size();
  gWorldObjects.push_back(object);

  const float cellSize = std::max(gWorldObjectGridCellSize, 0.5f);
  const int cellX = static_cast<int>(std::floor(object.position.x / cellSize));
  const int cellZ = static_cast<int>(std::floor(object.position.z / cellSize));

  gWorldObjectGrid[WorldObjectCellKey(cellX, cellZ)].push_back(index);
}

static bool IsPointFarEnoughFromWorldObjects(const glm::vec3 &candidate,
                                             float minDistance,
                                             const std::string &objectType) {
  const float cellSize = std::max(gWorldObjectGridCellSize, 0.5f);
  const int centerX = static_cast<int>(std::floor(candidate.x / cellSize));
  const int centerZ = static_cast<int>(std::floor(candidate.z / cellSize));
  const int cellRadius =
      std::max(1, static_cast<int>(std::ceil(minDistance / cellSize)) + 1);
  const float minDistanceSquared = minDistance * minDistance;

  for (int dz = -cellRadius; dz <= cellRadius; ++dz) {
    for (int dx = -cellRadius; dx <= cellRadius; ++dx) {
      const auto it =
          gWorldObjectGrid.find(WorldObjectCellKey(centerX + dx, centerZ + dz));

      if (it == gWorldObjectGrid.end())
        continue;

      for (const size_t objectIndex : it->second) {
        if (objectIndex >= gWorldObjects.size())
          continue;

        const WorldObjectInstance &object = gWorldObjects[objectIndex];
        if (object.objectType != objectType)
          continue;
        const float ddx = candidate.x - object.position.x;
        const float ddz = candidate.z - object.position.z;

        if (ddx * ddx + ddz * ddz < minDistanceSquared)
          return false;
      }
    }
  }

  return true;
}

static std::vector<std::string> ParseBiomeTypeList(const std::string &source) {
  std::vector<std::string> result;
  std::stringstream stream(source);
  std::string item;
  while (std::getline(stream, item, ',')) {
    const size_t first = item.find_first_not_of(" \t");
    const size_t last = item.find_last_not_of(" \t");
    if (first != std::string::npos)
      result.push_back(item.substr(first, last - first + 1));
  }
  return result;
}

static std::string ChooseBiomeObjectType(const BiomeDefinition &biome,
                                         std::mt19937 &rng) {
  std::vector<std::string> allowed =
      ParseBiomeTypeList(biome.spawnableObjectTypes);
  const std::vector<std::string> blocked =
      ParseBiomeTypeList(biome.nonSpawnableObjectTypes);
  allowed.erase(std::remove_if(allowed.begin(), allowed.end(),
                               [&](const std::string &value) {
                                 return std::find(blocked.begin(),
                                                  blocked.end(),
                                                  value) != blocked.end();
                               }),
                allowed.end());
  if (allowed.empty())
    return {};
  std::uniform_int_distribution<size_t> pick(0, allowed.size() - 1);
  return allowed[pick(rng)];
}

static void GenerateWorldObjectsForChunk(int chunkX, int chunkZ) {
  if (gBiomes.empty())
    return;

  const float chunkWidth = std::max(gWorldSettings.chunkWidth, 4.0f);
  const float chunkLength = std::max(gWorldSettings.chunkLength, 4.0f);
  const float minX = static_cast<float>(chunkX) * chunkWidth;
  const float minZ = static_cast<float>(chunkZ) * chunkLength;
  const float maxX = minX + chunkWidth;
  const float maxZ = minZ + chunkLength;

  const uint32_t seed = Hash2D(chunkX, chunkZ, gWorldSettings.seed, 0x0B1EC7u);

  std::mt19937 rng(seed);
  std::uniform_real_distribution<float> unit(0.0f, 1.0f);
  std::uniform_real_distribution<float> angleDistribution(0.0f, 2.0f * PI);

  std::vector<glm::vec3> localAccepted;
  localAccepted.reserve(64);

  // A deterministic seed point starts the circle/annulus growth.
  glm::vec3 root(glm::mix(minX, maxX, unit(rng)), 0.0f,
                 glm::mix(minZ, maxZ, unit(rng)));
  root.y = GetWorldTerrainHeight(root.x, root.z) + 0.65f;
  const BiomeSample rootBiome = GetBiomeSample(root.x, root.z);

  const BiomeDefinition &rootDefinition = gBiomes[rootBiome.primary];
  const int minimumCount = std::clamp(rootDefinition.minObjectsPerChunk, 0, 48);
  const int maximumCount =
      std::clamp(rootDefinition.maxObjectsPerChunk, minimumCount, 48);
  std::uniform_int_distribution<int> countDistribution(minimumCount,
                                                       maximumCount);
  const int targetObjects = countDistribution(rng);
  if (targetObjects <= 0)
    return;
  const std::string rootType = ChooseBiomeObjectType(rootDefinition, rng);
  if (rootType.empty())
    return;
  WorldObjectInstance rootObject{root, glm::vec3(0.65f), rootBiome.color,
                                 angleDistribution(rng), rootBiome.primary};
  rootObject.objectType = rootType;
  AddWorldObject(rootObject);
  localAccepted.push_back(root);

  const int maxAttempts = 900;

  for (int attempt = 0; attempt < maxAttempts &&
                        static_cast<int>(localAccepted.size()) < targetObjects;
       ++attempt) {
    const glm::vec3 &base =
        localAccepted[static_cast<size_t>(rng() % localAccepted.size())];
    const BiomeSample baseBiome = GetBiomeSample(base.x, base.z);
    const BiomeDefinition &baseDefinition = gBiomes[baseBiome.primary];

    const float minDistance = std::max(0.5f, baseDefinition.objectMinDistance);
    const float maxDistance =
        std::max(minDistance + 0.1f, baseDefinition.objectMaxDistance);
    const float radius = glm::mix(minDistance, maxDistance, unit(rng));
    const float angle = angleDistribution(rng);

    glm::vec3 candidate = base;
    candidate.x += std::cos(angle) * radius;
    candidate.z += std::sin(angle) * radius;

    if (candidate.x < minX || candidate.x >= maxX || candidate.z < minZ ||
        candidate.z >= maxZ) {
      continue;
    }

    const BiomeSample candidateBiome = GetBiomeSample(candidate.x, candidate.z);
    const BiomeDefinition &candidateDefinition =
        gBiomes[candidateBiome.primary];
    const float candidateMinDistance =
        std::max(0.5f, candidateDefinition.objectMinDistance);
    const std::string candidateType =
        ChooseBiomeObjectType(candidateDefinition, rng);
    if (candidateType.empty())
      continue;

    if (!IsPointFarEnoughFromWorldObjects(candidate, candidateMinDistance,
                                          candidateType)) {
      continue;
    }

    bool linkedToCircle = false;
    for (const glm::vec3 &accepted : localAccepted) {
      const glm::vec2 delta(candidate.x - accepted.x, candidate.z - accepted.z);
      const float distance = glm::length(delta);

      if (distance >= candidateMinDistance && distance <= maxDistance) {
        linkedToCircle = true;
        break;
      }
    }

    if (!linkedToCircle) {
      continue;
    }

    candidate.y = GetWorldTerrainHeight(candidate.x, candidate.z) + 0.65f;
    const float cubeScale = glm::mix(0.45f, 0.90f, unit(rng));
    WorldObjectInstance instance{candidate, glm::vec3(cubeScale),
                                 candidateBiome.color, angleDistribution(rng),
                                 candidateBiome.primary};
    instance.objectType = candidateType;
    AddWorldObject(instance);
    localAccepted.push_back(candidate);
  }
}

static void UpdateInfiniteWorld(const EditorCamera &camera,
                                bool force = false) {
  if (!gWorldSettings.enabled || gBiomes.empty())
    return;

  const float chunkWidth = std::max(gWorldSettings.chunkWidth, 4.0f);
  const float chunkLength = std::max(gWorldSettings.chunkLength, 4.0f);
  const int centerX =
      static_cast<int>(std::floor(camera.position.x / chunkWidth));
  const int centerZ =
      static_cast<int>(std::floor(camera.position.z / chunkLength));

  if (!force && !gWorldNeedsRebuild && centerX == gWorldCenterChunkX &&
      centerZ == gWorldCenterChunkZ) {
    return;
  }

  for (WorldTerrainChunk &chunk : gWorldChunks)
    chunk.Destroy();

  gWorldChunks.clear();
  gWorldObjects.clear();
  gWorldObjectGrid.clear();

  gWorldObjectGridCellSize = 1000000.0f;
  for (const BiomeDefinition &biome : gBiomes)
    gWorldObjectGridCellSize = std::min(
        gWorldObjectGridCellSize, std::max(0.5f, biome.objectMinDistance));
  if (gWorldObjectGridCellSize > 999999.0f)
    gWorldObjectGridCellSize = 5.0f;

  const int radius = std::clamp(gWorldSettings.viewDistance, 1, 12);

  // Build in a deterministic order. Later we can make this a threaded
  // streaming queue without changing the terrain generation itself.
  for (int dz = -radius; dz <= radius; ++dz) {
    for (int dx = -radius; dx <= radius; ++dx) {
      WorldTerrainChunk chunk;
      chunk.chunkX = centerX + dx;
      chunk.chunkZ = centerZ + dz;
      BuildWorldTerrainChunk(chunk);
      gWorldChunks.push_back(std::move(chunk));
    }
  }

  for (int dz = -radius; dz <= radius; ++dz) {
    for (int dx = -radius; dx <= radius; ++dx)
      GenerateWorldObjectsForChunk(centerX + dx, centerZ + dz);
  }

  gWorldCenterChunkX = centerX;
  gWorldCenterChunkZ = centerZ;
  gWorldNeedsRebuild = false;
}

static float WorldFarClip() {
  return std::max(
      500.0f,
      std::max(std::max(gWorldSettings.chunkWidth, gWorldSettings.chunkLength),
               4.0f) *
          static_cast<float>(std::clamp(gWorldSettings.viewDistance, 1, 12) +
                             2) *
          2.5f);
}

static std::vector<BiomeDefinition> MakeDefaultBiomes() {
  return {{"Grassland", glm::vec3(0.18f, 0.40f, 0.06f),
           glm::vec3(0.52f, 0.82f, 0.20f), 90.0f, 180.0f, 5.0f, 16.0f},
          {"Desert", glm::vec3(0.55f, 0.34f, 0.10f),
           glm::vec3(0.95f, 0.78f, 0.36f), 100.0f, 220.0f, 9.0f, 26.0f},
          {"Snow", glm::vec3(0.65f, 0.72f, 0.78f),
           glm::vec3(0.98f, 0.99f, 1.0f), 80.0f, 170.0f, 7.0f, 20.0f}};
}

static void AddTri(std::vector<MeshVertex> &v, std::vector<unsigned int> &i,
                   const glm::vec3 &a, const glm::vec3 &b, const glm::vec3 &c,
                   const glm::vec3 &n) {
  unsigned int base = static_cast<unsigned int>(v.size());
  v.push_back({a, n});
  v.push_back({b, n});
  v.push_back({c, n});
  i.push_back(base);
  i.push_back(base + 1);
  i.push_back(base + 2);
}

static void AddQuad(std::vector<MeshVertex> &v, std::vector<unsigned int> &i,
                    const glm::vec3 &a, const glm::vec3 &b, const glm::vec3 &c,
                    const glm::vec3 &d, const glm::vec3 &n) {
  AddTri(v, i, a, b, c, n);
  AddTri(v, i, a, c, d, n);
}

static void BuildCube(std::vector<MeshVertex> &v,
                      std::vector<unsigned int> &i) {
  const glm::vec3 p[8] = {{-1, -1, -1}, {1, -1, -1}, {1, 1, -1}, {-1, 1, -1},
                          {-1, -1, 1},  {1, -1, 1},  {1, 1, 1},  {-1, 1, 1}};
  AddQuad(v, i, p[4], p[5], p[6], p[7], {0, 0, 1});
  AddQuad(v, i, p[1], p[0], p[3], p[2], {0, 0, -1});
  AddQuad(v, i, p[0], p[4], p[7], p[3], {-1, 0, 0});
  AddQuad(v, i, p[5], p[1], p[2], p[6], {1, 0, 0});
  AddQuad(v, i, p[3], p[7], p[6], p[2], {0, 1, 0});
  AddQuad(v, i, p[0], p[1], p[5], p[4], {0, -1, 0});
}

static void BuildPlane(std::vector<MeshVertex> &v,
                       std::vector<unsigned int> &i) {
  // Counter-clockwise from above so the plane normal points +Y.
  AddQuad(v, i, {-3, 0, -3}, {-3, 0, 3}, {3, 0, 3}, {3, 0, -3}, {0, 1, 0});
}

static void BuildSphere(std::vector<MeshVertex> &v,
                        std::vector<unsigned int> &i) {
  constexpr int segments = 32;
  constexpr int rings = 16;
  for (int r = 0; r <= rings; ++r) {
    float phi = PI * float(r) / float(rings);
    float y = std::cos(phi);
    float radius = std::sin(phi);
    for (int s = 0; s <= segments; ++s) {
      float theta = 2.0f * PI * float(s) / float(segments);
      glm::vec3 n(radius * std::cos(theta), y, radius * std::sin(theta));
      v.push_back({n, n});
    }
  }
  for (int r = 0; r < rings; ++r)
    for (int s = 0; s < segments; ++s) {
      unsigned int a = r * (segments + 1) + s;
      unsigned int b = a + 1;
      unsigned int c = (r + 1) * (segments + 1) + s + 1;
      unsigned int d = (r + 1) * (segments + 1) + s;
      i.insert(i.end(), {a, b, c, a, c, d});
    }
}

static void BuildCylinder(std::vector<MeshVertex> &v,
                          std::vector<unsigned int> &i, bool cone) {
  constexpr int segments = 32;
  constexpr float radius = 1.0f;
  constexpr float height = 2.0f;
  for (int s = 0; s < segments; ++s) {
    float a0 = 2.0f * PI * float(s) / segments;
    float a1 = 2.0f * PI * float(s + 1) / segments;
    float rTop = cone ? 0.0f : radius;
    glm::vec3 b0 = {radius * std::cos(a0), -height * 0.5f,
                    radius * std::sin(a0)};
    glm::vec3 b1 = {radius * std::cos(a1), -height * 0.5f,
                    radius * std::sin(a1)};
    glm::vec3 t0 = {rTop * std::cos(a0), height * 0.5f, rTop * std::sin(a0)};
    glm::vec3 t1 = {rTop * std::cos(a1), height * 0.5f, rTop * std::sin(a1)};
    glm::vec3 n = glm::normalize(glm::vec3(std::cos((a0 + a1) * 0.5f),
                                           cone ? radius / height : 0.0f,
                                           std::sin((a0 + a1) * 0.5f)));
    // Side faces must wind CCW when viewed from outside.
    AddQuad(v, i, b0, t0, t1, b1, n);

    // Bottom cap faces downward.
    AddTri(v, i, {0, -height * 0.5f, 0}, b0, b1, {0, -1, 0});

    // A cylinder also has a top cap facing +Y.
    if (!cone)
      AddTri(v, i, {0, height * 0.5f, 0}, t1, t0, {0, 1, 0});
  }
}

static MeshGPU MakeMesh(PrimitiveType type) {
  std::vector<MeshVertex> v;
  std::vector<unsigned int> i;
  switch (type) {
  case PrimitiveType::Cube:
    BuildCube(v, i);
    break;
  case PrimitiveType::Sphere:
    BuildSphere(v, i);
    break;
  case PrimitiveType::Cylinder:
    BuildCylinder(v, i, false);
    break;
  case PrimitiveType::Cone:
    BuildCylinder(v, i, true);
    break;
  case PrimitiveType::Plane:
    BuildPlane(v, i);
    break;
  case PrimitiveType::Terrain:
    break; // Terrain is generated separately.
  }
  MeshGPU mesh;
  mesh.Create(v, i);
  return mesh;
}

// Vertex-accurate collision for the original primitive meshes.
// CPU collider vertices are produced by the SAME BuildCube/BuildSphere/etc
// routines as the OpenGL meshes; a single Transform::Matrix() transforms both.
// All currently supported solid primitive meshes are convex. For concave
// imported models, a triangle-mesh/BVH or convex decomposition is necessary.
struct CollisionMeshCPU {
  std::vector<glm::vec3> vertices;
  std::vector<std::pair<unsigned int, unsigned int>> edges;
};

static const CollisionMeshCPU &GetCollisionMesh(PrimitiveType type) {
  static std::array<CollisionMeshCPU, 6> cache;
  static std::array<bool, 6> initialized{};
  const size_t slot = static_cast<size_t>(type);
  if (!initialized[slot]) {
    initialized[slot] = true;
    std::vector<MeshVertex> renderVertices;
    std::vector<unsigned int> indices;
    switch (type) {
    case PrimitiveType::Cube:
      BuildCube(renderVertices, indices);
      break;
    case PrimitiveType::Sphere:
      BuildSphere(renderVertices, indices);
      break;
    case PrimitiveType::Cylinder:
      BuildCylinder(renderVertices, indices, false);
      break;
    case PrimitiveType::Cone:
      BuildCylinder(renderVertices, indices, true);
      break;
    case PrimitiveType::Plane:
      BuildPlane(renderVertices, indices);
      break;
    case PrimitiveType::Terrain:
      break;
    }
    CollisionMeshCPU &mesh = cache[slot];
    std::vector<unsigned int> remap(renderVertices.size(), 0);
    for (size_t i = 0; i < renderVertices.size(); ++i) {
      const glm::vec3 p = renderVertices[i].position;
      unsigned int found = static_cast<unsigned int>(mesh.vertices.size());
      for (unsigned int j = 0; j < mesh.vertices.size(); ++j) {
        const glm::vec3 d = p - mesh.vertices[j];
        if (glm::dot(d, d) < 1e-10f) {
          found = j;
          break;
        }
      }
      if (found == mesh.vertices.size())
        mesh.vertices.push_back(p);
      remap[i] = found;
    }
    std::unordered_set<std::uint64_t> visited;
    for (size_t i = 0; i + 2 < indices.size(); i += 3) {
      const unsigned int v[3] = {remap[indices[i]], remap[indices[i + 1]],
                                 remap[indices[i + 2]]};
      for (int edge = 0; edge < 3; ++edge) {
        unsigned int a = v[edge], b = v[(edge + 1) % 3];
        if (a == b)
          continue;
        if (a > b)
          std::swap(a, b);
        const std::uint64_t key = (std::uint64_t(a) << 32) | b;
        if (visited.insert(key).second)
          mesh.edges.emplace_back(a, b);
      }
    }
  }
  return cache[slot];
}

// The manual collider retains the user's custom min/max box. Automatic
// colliders for solid meshes use their real vertices, not the box corners.
static glm::vec3 SupportCollider(const SceneObject &object,
                                 const glm::mat4 &model,
                                 const glm::vec3 &direction) {
  const glm::vec3 localDirection =
      glm::vec3(glm::transpose(model) * glm::vec4(direction, 0.0f));
  glm::vec3 bestPoint(0.0f);
  float bestDot = -std::numeric_limits<float>::infinity();
  if (object.body.autoHitbox && object.primitive != PrimitiveType::Plane &&
      object.primitive != PrimitiveType::Terrain) {
    const auto &points = GetCollisionMesh(object.primitive).vertices;
    for (const glm::vec3 &p : points) {
      const float d = glm::dot(p, localDirection);
      if (d > bestDot) {
        bestDot = d;
        bestPoint = p;
      }
    }
  } else {
    const glm::vec3 lo = object.body.hitboxMin;
    const glm::vec3 hi = object.body.hitboxMax;
    for (int i = 0; i < 8; ++i) {
      const glm::vec3 p((i & 1) ? hi.x : lo.x, (i & 2) ? hi.y : lo.y,
                        (i & 4) ? hi.z : lo.z);
      const float d = glm::dot(p, localDirection);
      if (d > bestDot) {
        bestDot = d;
        bestPoint = p;
      }
    }
  }
  return glm::vec3(model * glm::vec4(bestPoint, 1.0f));
}

static glm::vec3 MinkowskiSupport(const SceneObject &a, const SceneObject &b,
                                  const glm::mat4 &ma, const glm::mat4 &mb,
                                  const glm::vec3 &direction) {
  return SupportCollider(a, ma, direction) - SupportCollider(b, mb, -direction);
}

static glm::vec3 SafePerpendicular(const glm::vec3 &a) {
  const glm::vec3 base =
      (std::abs(a.x) < 0.75f) ? glm::vec3(1, 0, 0) : glm::vec3(0, 1, 0);
  return glm::cross(a, base);
}

static bool AdvanceSimplex(std::vector<glm::vec3> &simplex,
                           glm::vec3 &direction) {
  const glm::vec3 a = simplex[0];
  const glm::vec3 ao = -a;
  if (simplex.size() == 2) {
    const glm::vec3 b = simplex[1];
    const glm::vec3 ab = b - a;
    if (glm::dot(ab, ao) > 0.0f) {
      direction = glm::cross(glm::cross(ab, ao), ab);
      if (glm::dot(direction, direction) < 1e-12f)
        direction = SafePerpendicular(ab);
    } else {
      simplex = {a};
      direction = ao;
    }
    return false;
  }
  if (simplex.size() == 3) {
    const glm::vec3 b = simplex[1], c = simplex[2];
    const glm::vec3 ab = b - a, ac = c - a;
    const glm::vec3 abc = glm::cross(ab, ac);
    if (glm::dot(glm::cross(abc, ac), ao) > 0.0f) {
      if (glm::dot(ac, ao) > 0.0f) {
        simplex = {a, c};
        direction = glm::cross(glm::cross(ac, ao), ac);
      } else {
        simplex = {a, b};
        return AdvanceSimplex(simplex, direction);
      }
    } else if (glm::dot(glm::cross(ab, abc), ao) > 0.0f) {
      simplex = {a, b};
      return AdvanceSimplex(simplex, direction);
    } else {
      if (glm::dot(abc, ao) > 0.0f)
        direction = abc;
      else {
        simplex = {a, c, b};
        direction = -abc;
      }
    }
    if (glm::dot(direction, direction) < 1e-12f)
      direction = SafePerpendicular(ab);
    return false;
  }
  if (simplex.size() == 4) {
    const glm::vec3 b = simplex[1], c = simplex[2], d = simplex[3];
    auto outside = [&](glm::vec3 q, glm::vec3 r, glm::vec3 opposite,
                       glm::vec3 &normal) -> bool {
      normal = glm::cross(q - a, r - a);
      if (glm::dot(normal, opposite - a) > 0.0f)
        normal = -normal;
      return glm::dot(normal, ao) > 1e-8f;
    };
    glm::vec3 n(0.0f);
    if (outside(b, c, d, n)) {
      simplex = {a, b, c};
      direction = n;
      return false;
    }
    if (outside(c, d, b, n)) {
      simplex = {a, c, d};
      direction = n;
      return false;
    }
    if (outside(d, b, c, n)) {
      simplex = {a, d, b};
      direction = n;
      return false;
    }
    return true; // Origin enclosed by the tetrahedron.
  }
  direction = ao;
  return false;
}

static bool ConvexGJK(const SceneObject &a, const SceneObject &b,
                      const glm::mat4 &ma, const glm::mat4 &mb,
                      std::vector<glm::vec3> &simplex) {
  glm::vec3 direction = b.transform.position - a.transform.position;
  if (glm::dot(direction, direction) < 1e-10f)
    direction = {1, 0, 0};
  simplex.clear();
  simplex.push_back(MinkowskiSupport(a, b, ma, mb, direction));
  direction = -simplex[0];
  for (int i = 0; i < 48; ++i) {
    if (glm::dot(direction, direction) < 1e-14f)
      return false; // Degenerate simplex, don't invent a contact.
    const glm::vec3 p = MinkowskiSupport(a, b, ma, mb, direction);
    if (glm::dot(p, direction) < 1e-7f)
      return false;
    simplex.insert(simplex.begin(), p);
    if (AdvanceSimplex(simplex, direction))
      return true;
  }
  return false;
}

struct EPAFace {
  int a, b, c;
  glm::vec3 normal;
  float distance;
};
static bool MakeEPAFace(const std::vector<glm::vec3> &points, int a, int b,
                        int c, EPAFace &face) {
  glm::vec3 normal = glm::cross(points[b] - points[a], points[c] - points[a]);
  const float len2 = glm::dot(normal, normal);
  if (len2 < 1e-13f)
    return false;
  normal /= std::sqrt(len2);
  if (glm::dot(normal, points[a]) < 0.0f) {
    std::swap(b, c);
    normal = -normal;
  }
  face = {a, b, c, normal, std::max(0.0f, glm::dot(normal, points[a]))};
  return true;
}

static bool ConvexEPA(const SceneObject &a, const SceneObject &b,
                      const glm::mat4 &ma, const glm::mat4 &mb,
                      std::vector<glm::vec3> points, glm::vec3 &outNormal,
                      float &outDepth) {
  if (points.size() != 4)
    return false;
  std::vector<EPAFace> faces;
  for (const auto &tri :
       {std::array<int, 3>{0, 1, 2}, {0, 3, 1}, {0, 2, 3}, {1, 3, 2}}) {
    EPAFace face;
    if (MakeEPAFace(points, tri[0], tri[1], tri[2], face))
      faces.push_back(face);
  }
  if (faces.size() != 4)
    return false;

  for (int iteration = 0; iteration < 64 && faces.size() < 1024; ++iteration) {
    const auto closest = std::min_element(
        faces.begin(), faces.end(), [](const EPAFace &x, const EPAFace &y) {
          return x.distance < y.distance;
        });
    const EPAFace candidate = *closest;
    const glm::vec3 newPoint = MinkowskiSupport(a, b, ma, mb, candidate.normal);
    const float supportDist = glm::dot(newPoint, candidate.normal);
    if (supportDist - candidate.distance < 0.0005f) {
      outNormal = candidate.normal;
      outDepth = std::max(0.0f, candidate.distance);
      return outDepth > 1e-6f;
    }
    const int newIndex = static_cast<int>(points.size());
    points.push_back(newPoint);
    std::vector<std::pair<int, int>> boundary;
    auto edge = [&](int x, int y) {
      const auto it =
          std::find(boundary.begin(), boundary.end(), std::make_pair(y, x));
      if (it != boundary.end())
        boundary.erase(it);
      else
        boundary.emplace_back(x, y);
    };
    for (size_t i = 0; i < faces.size();) {
      const EPAFace face = faces[i];
      if (glm::dot(face.normal, newPoint - points[face.a]) > 0.00001f) {
        edge(face.a, face.b);
        edge(face.b, face.c);
        edge(face.c, face.a);
        faces.erase(faces.begin() + static_cast<std::ptrdiff_t>(i));
      } else
        ++i;
    }
    if (boundary.empty())
      return false;
    for (const auto &e : boundary) {
      EPAFace face;
      if (MakeEPAFace(points, e.first, e.second, newIndex, face))
        faces.push_back(face);
    }
    if (faces.empty())
      return false;
  }
  return false;
}

static const char *PrimitiveName(PrimitiveType type) {
  switch (type) {
  case PrimitiveType::Cube:
    return "Cube";
  case PrimitiveType::Sphere:
    return "Sphere";
  case PrimitiveType::Cylinder:
    return "Cylinder";
  case PrimitiveType::Cone:
    return "Cone";
  case PrimitiveType::Plane:
    return "Plane";
  case PrimitiveType::Terrain:
    return "Terrain";
  }
  return "Cube";
}

// Procedural Terrain

struct TerrainSettings {
  int resolution = 65;
  float spacing = 0.5f;
  float startingHeight = 0.0f;
  float range = 1.0f;
  unsigned int seed = std::random_device{}();
};

// CPU copy of the currently generated terrain surface. The GPU mesh is
// still the thing that renders, but the CPU copy lets the editor raycast
// the actual triangles instead of treating the whole terrain rectangle as
// clickable.
static std::vector<glm::vec3> gTerrainPositions;
// Audio system

struct AudioSystem {
  SDL_AudioStream *stream = nullptr;
  float masterVolume = 0.35f;
  bool enabled = true;

  bool Init() {
    SDL_AudioSpec spec{};
    spec.freq = 48000;
    spec.format = SDL_AUDIO_F32;
    spec.channels = 2;

    stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec,
                                       nullptr, nullptr);

    if (!stream) {
      std::fprintf(stderr, "Audio init failed: %s\n", SDL_GetError());
      enabled = false;
      return false;
    }

    if (!SDL_ResumeAudioStreamDevice(stream)) {
      std::fprintf(stderr, "Audio resume failed: %s\n", SDL_GetError());
      SDL_DestroyAudioStream(stream);
      stream = nullptr;
      enabled = false;
      return false;
    }

    return true;
  }

  void PlayTone(float frequency, float duration, float volume = 0.08f) {
    if (!enabled || !stream)
      return;

    frequency = std::max(30.0f, frequency);
    duration = ClampF(duration, 0.01f, 0.50f);
    volume = ClampF(volume * masterVolume, 0.0f, 1.0f);

    constexpr int sampleRate = 48000;
    const int sampleCount = static_cast<int>(duration * sampleRate);
    std::vector<float> samples(static_cast<size_t>(sampleCount) * 2u);

    for (int i = 0; i < sampleCount; ++i) {
      const float t = static_cast<float>(i) / static_cast<float>(sampleRate);
      const float envelope =
          std::min(1.0f, t * 90.0f) * std::min(1.0f, (duration - t) * 35.0f);
      const float sample =
          std::sin(2.0f * PI * frequency * t) * volume * envelope;
      samples[static_cast<size_t>(i) * 2u + 0u] = sample;
      samples[static_cast<size_t>(i) * 2u + 1u] = sample;
    }

    SDL_PutAudioStreamData(stream, samples.data(),
                           static_cast<int>(samples.size() * sizeof(float)));
  }

  void Destroy() {
    if (stream)
      SDL_DestroyAudioStream(stream);
    stream = nullptr;
  }
};

static AudioSystem gAudio;

// Physics / automatic hitboxes

static void GetPrimitiveLocalBounds(PrimitiveType type, glm::vec3 &outMin,
                                    glm::vec3 &outMax) {
  switch (type) {
  case PrimitiveType::Cube:
  case PrimitiveType::Sphere:
    outMin = glm::vec3(-1.0f);
    outMax = glm::vec3(1.0f);
    break;
  case PrimitiveType::Cylinder:
  case PrimitiveType::Cone:
    outMin = glm::vec3(-1.0f);
    outMax = glm::vec3(1.0f);
    break;
  case PrimitiveType::Plane:
    outMin = glm::vec3(-3.0f, -0.05f, -3.0f);
    outMax = glm::vec3(3.0f, 0.05f, 3.0f);
    break;
  case PrimitiveType::Terrain:
    outMin = glm::vec3(-1.0f);
    outMax = glm::vec3(1.0f);
    break;
  }
}

static float PrimitiveVolume(PrimitiveType type, const glm::vec3 &scale) {
  const glm::vec3 s = glm::abs(scale);
  switch (type) {
  case PrimitiveType::Cube:
    return 8.0f * s.x * s.y * s.z;
  case PrimitiveType::Sphere:
    return (4.0f / 3.0f) * PI * s.x * s.y * s.z;
  case PrimitiveType::Cylinder: {
    const float radius = std::max(s.x, s.z);
    return PI * radius * radius * (2.0f * s.y);
  }
  case PrimitiveType::Cone: {
    const float radius = std::max(s.x, s.z);
    return (PI * radius * radius * (2.0f * s.y)) / 3.0f;
  }
  case PrimitiveType::Plane:
  case PrimitiveType::Terrain:
    return 0.0f;
  }
  return 1.0f;
}

static void RefreshAutoPhysics(SceneObject &object) {
  if (object.body.autoHitbox) {
    GetPrimitiveLocalBounds(object.primitive, object.body.hitboxMin,
                            object.body.hitboxMax);
    object.localBoundsMin = object.body.hitboxMin;
    object.localBoundsMax = object.body.hitboxMax;
  }

  if (object.body.autoWeight) {
    const float volume =
        PrimitiveVolume(object.primitive, object.transform.scale);
    object.body.mass =
        std::max(0.01f, volume * std::max(0.001f, object.body.density));
  }

  object.body.mass = std::max(0.01f, object.body.mass);
  object.body.bounce = ClampF(object.body.bounce, 0.0f, 1.0f);
  object.body.friction = ClampF(object.body.friction, 0.0f, 1.0f);
}

static void GetWorldAABB(const SceneObject &object, glm::vec3 &outMin,
                         glm::vec3 &outMax) {
  const glm::vec3 &localMin = object.body.hitboxMin;
  const glm::vec3 &localMax = object.body.hitboxMax;
  const glm::mat4 model = object.transform.Matrix();

  outMin = glm::vec3(1.0e30f);
  outMax = glm::vec3(-1.0e30f);
  if (object.body.autoHitbox && object.primitive != PrimitiveType::Plane &&
      object.primitive != PrimitiveType::Terrain) {
    // AABB broadphase comes from transformed REAL mesh vertices, not a
    // rotated cube surrounding the primitive's original local box.
    for (const glm::vec3 &local : GetCollisionMesh(object.primitive).vertices) {
      const glm::vec3 world = glm::vec3(model * glm::vec4(local, 1.0f));
      outMin = glm::min(outMin, world);
      outMax = glm::max(outMax, world);
    }
    return;
  }
  for (int i = 0; i < 8; ++i) {
    const glm::vec3 corner((i & 1) ? localMax.x : localMin.x,
                           (i & 2) ? localMax.y : localMin.y,
                           (i & 4) ? localMax.z : localMin.z);
    const glm::vec3 world = glm::vec3(model * glm::vec4(corner, 1.0f));
    outMin = glm::min(outMin, world);
    outMax = glm::max(outMax, world);
  }
}

static bool AABBOverlap(const glm::vec3 &minA, const glm::vec3 &maxA,
                        const glm::vec3 &minB, const glm::vec3 &maxB,
                        glm::vec3 &outNormal, float &outPenetration) {
  const float overlapX = std::min(maxA.x, maxB.x) - std::max(minA.x, minB.x);
  const float overlapY = std::min(maxA.y, maxB.y) - std::max(minA.y, minB.y);
  const float overlapZ = std::min(maxA.z, maxB.z) - std::max(minA.z, minB.z);
  if (overlapX <= 0.0f || overlapY <= 0.0f || overlapZ <= 0.0f)
    return false;

  const glm::vec3 centerA = (minA + maxA) * 0.5f;
  const glm::vec3 centerB = (minB + maxB) * 0.5f;

  outPenetration = overlapX;
  outNormal = glm::vec3(centerB.x >= centerA.x ? 1.0f : -1.0f, 0.0f, 0.0f);
  if (overlapY < outPenetration) {
    outPenetration = overlapY;
    outNormal = glm::vec3(0.0f, centerB.y >= centerA.y ? 1.0f : -1.0f, 0.0f);
  }
  if (overlapZ < outPenetration) {
    outPenetration = overlapZ;
    outNormal = glm::vec3(0.0f, 0.0f, centerB.z >= centerA.z ? 1.0f : -1.0f);
  }
  return true;
}

static void ApplyImpulse(SceneObject &object, const glm::vec3 &impulse) {
  if (!object.components.physics || object.body.isKinematic)
    return;

  const float invMass = 1.0f / std::max(object.body.mass, 0.0001f);
  object.body.velocity += impulse * invMass;
}

static void MarkGroundedFromContact(SceneObject &object,
                                    const glm::vec3 &contactNormal) {
  if (contactNormal.y > 0.55f && object.components.physics &&
      !object.body.isKinematic) {
    object.body.grounded = true;
    if (object.body.velocity.y < 0.0f)
      object.body.velocity.y = 0.0f;
  }
}

static void ApplyFrictionImpulse(SceneObject &a, SceneObject &b,
                                 const glm::vec3 &normal,
                                 float normalImpulseMagnitude,
                                 float invMassSum) {
  if (invMassSum <= 0.0f || normalImpulseMagnitude <= 0.0f)
    return;

  const glm::vec3 relativeVelocity = b.body.velocity - a.body.velocity;
  glm::vec3 tangent =
      relativeVelocity - normal * glm::dot(relativeVelocity, normal);
  const float tangentLength = glm::length(tangent);
  if (tangentLength < 0.000001f)
    return;

  tangent /= tangentLength;

  float tangentImpulseMagnitude =
      -glm::dot(relativeVelocity, tangent) / invMassSum;

  const float friction = std::sqrt(ClampF(a.body.friction, 0.0f, 1.0f) *
                                   ClampF(b.body.friction, 0.0f, 1.0f));

  const float maxFriction = normalImpulseMagnitude * friction;
  tangentImpulseMagnitude =
      ClampF(tangentImpulseMagnitude, -maxFriction, maxFriction);

  const glm::vec3 impulse = tangent * tangentImpulseMagnitude;
  ApplyImpulse(a, -impulse);
  ApplyImpulse(b, impulse);
}

static glm::vec3 GetTerrainNormal(float x, float z) {
  const float sampleDistance = 0.15f;
  const float hL = GetWorldTerrainHeight(x - sampleDistance, z);
  const float hR = GetWorldTerrainHeight(x + sampleDistance, z);
  const float hD = GetWorldTerrainHeight(x, z - sampleDistance);
  const float hU = GetWorldTerrainHeight(x, z + sampleDistance);

  const float dYdx = (hR - hL) / (2.0f * sampleDistance);
  const float dYdz = (hU - hD) / (2.0f * sampleDistance);

  return glm::normalize(glm::vec3(-dYdx, 1.0f, -dYdz));
}

static void ApplyTerrainCollision(SceneObject &object, float deltaTime) {
  if (!gWorldSettings.enabled)
    return;

  glm::vec3 minBounds, maxBounds;
  GetWorldAABB(object, minBounds, maxBounds);

  const float halfX = std::max(0.05f, (maxBounds.x - minBounds.x) * 0.5f);
  const float halfZ = std::max(0.05f, (maxBounds.z - minBounds.z) * 0.5f);
  const float x = object.transform.position.x;
  const float z = object.transform.position.z;

  // Sample the support area rather than only the object's center.
  // This prevents large objects from sinking into uneven terrain.
  const float ground = std::max({GetWorldTerrainHeight(x, z),
                                 GetWorldTerrainHeight(x - halfX, z - halfZ),
                                 GetWorldTerrainHeight(x - halfX, z + halfZ),
                                 GetWorldTerrainHeight(x + halfX, z - halfZ),
                                 GetWorldTerrainHeight(x + halfX, z + halfZ)});

  const float penetration = ground - minBounds.y;
  const bool touchingGround = penetration >= -0.01f;
  object.body.grounded = false;

  if (penetration > 0.0f) {
    object.transform.position.y += penetration + 0.001f;
    GetWorldAABB(object, minBounds, maxBounds);
  }

  if (!touchingGround)
    return;

  const glm::vec3 normal = GetTerrainNormal(x, z);
  const float velocityAlongNormal = glm::dot(object.body.velocity, normal);

  // Bounce only when moving into the terrain.
  if (velocityAlongNormal < 0.0f) {
    const float restitution = ClampF(object.body.bounce, 0.0f, 1.0f);
    object.body.velocity -= (1.0f + restitution) * velocityAlongNormal * normal;
  }

  // Coulomb-style friction. Only remove velocity along the surface.
  const glm::vec3 tangentVelocity =
      object.body.velocity - normal * glm::dot(object.body.velocity, normal);

  const float speed = glm::length(tangentVelocity);
  if (speed > 0.000001f) {
    const float friction = ClampF(object.body.friction, 0.0f, 1.0f);
    const float frictionFactor =
        std::pow(std::max(0.0f, 1.0f - friction), deltaTime * 60.0f);

    object.body.velocity -= tangentVelocity * (1.0f - frictionFactor);
  }

  const float postCollisionNormalVelocity =
      glm::dot(object.body.velocity, normal);
  if (normal.y > 0.55f && postCollisionNormalVelocity < 0.75f)
    MarkGroundedFromContact(object, normal);
}

static void SolveRigidBodyCollision(SceneObject &a, SceneObject &b) {
  if (!a.components.hitbox || !b.components.hitbox)
    return;

  if (a.primitive == PrimitiveType::Terrain ||
      b.primitive == PrimitiveType::Terrain)
    return;

  const bool dynamicA = a.components.physics && !a.body.isKinematic;
  const bool dynamicB = b.components.physics && !b.body.isKinematic;

  if (!dynamicA && !dynamicB)
    return;

  glm::vec3 minA, maxA, minB, maxB;
  GetWorldAABB(a, minA, maxA);
  GetWorldAABB(b, minB, maxB);

  glm::vec3 broadphaseNormal;
  float broadphasePenetration = 0.0f;
  if (!AABBOverlap(minA, maxA, minB, maxB, broadphaseNormal,
                   broadphasePenetration))
    return;

  // GJK narrow phase tests the convex hull of the ACTUAL rendered vertices.
  // EPA supplies the separating direction and penetration for the existing
  // impulse/positional-correction solver. The AABB is only a broadphase.
  const glm::mat4 ma = a.transform.Matrix();
  const glm::mat4 mb = b.transform.Matrix();
  std::vector<glm::vec3> simplex;
  if (!ConvexGJK(a, b, ma, mb, simplex))
    return;
  glm::vec3 normal = broadphaseNormal;
  float penetration = broadphasePenetration;
  if (!ConvexEPA(a, b, ma, mb, simplex, normal, penetration)) {
    // Conservative fallback if EPA degenerates at a coplanar contact.
    // Project support points on the broadphase axis, never apply the
    // original box's unverified penetration to a mesh collider.
    normal = broadphaseNormal;
    const float maxA = glm::dot(SupportCollider(a, ma, normal), normal);
    const float minB = glm::dot(SupportCollider(b, mb, -normal), normal);
    penetration = std::max(0.0f, maxA - minB);
    if (penetration < 1e-6f)
      return;
  }

  const float invMassA =
      dynamicA ? 1.0f / std::max(a.body.mass, 0.0001f) : 0.0f;
  const float invMassB =
      dynamicB ? 1.0f / std::max(b.body.mass, 0.0001f) : 0.0f;
  const float invMassSum = invMassA + invMassB;
  if (invMassSum <= 0.0f)
    return;

  // Positional correction removes most of the overlap. The slop prevents
  // tiny floating-point overlaps from causing visible jitter.
  constexpr float slop = 0.002f;
  constexpr float correctionPercent = 0.85f;
  const float correction =
      std::max(0.0f, penetration - slop) * correctionPercent;

  if (dynamicA)
    a.transform.position -= normal * (correction * invMassA / invMassSum);
  if (dynamicB)
    b.transform.position += normal * (correction * invMassB / invMassSum);

  const glm::vec3 relativeVelocity = b.body.velocity - a.body.velocity;
  const float velocityAlongNormal = glm::dot(relativeVelocity, normal);

  // Already separating. Position correction above is still useful.
  if (velocityAlongNormal >= 0.0f)
    return;

  const float restitution = std::min(ClampF(a.body.bounce, 0.0f, 1.0f),
                                     ClampF(b.body.bounce, 0.0f, 1.0f));

  const float normalImpulseMagnitude =
      -(1.0f + restitution) * velocityAlongNormal / invMassSum;

  const glm::vec3 normalImpulse = normal * normalImpulseMagnitude;
  ApplyImpulse(a, -normalImpulse);
  ApplyImpulse(b, normalImpulse);

  ApplyFrictionImpulse(a, b, normal, normalImpulseMagnitude, invMassSum);

  // If the contact normal points upward for an object, that object is resting.
  if (dynamicA && normal.y < -0.55f)
    MarkGroundedFromContact(a, -normal);
  if (dynamicB && normal.y > 0.55f)
    MarkGroundedFromContact(b, normal);
}

// Shared 3D world gravity. Positive values pull bodies toward negative Y.
// Kept separate from the 2D world's gravity setting.
static float gPhysics3DGravity = 9.81f;
static double gPhysicsAccumulator = 0.0;

static void ResetPhysicsClock() { gPhysicsAccumulator = 0.0; }

static void SimulatePhysicsStep(std::vector<SceneObject> &objects, float dt) {
  const float gravity = std::max(0.0f, gPhysics3DGravity);

  // 1. Integrate forces.
  for (SceneObject &object : objects) {
    RefreshAutoPhysics(object);

    if (!object.components.physics || object.body.isKinematic ||
        object.primitive == PrimitiveType::Terrain) {
      object.body.force = glm::vec3(0.0f);
      continue;
    }

    object.body.grounded = false;

    if (object.body.useGravity) {
      object.body.velocity.y -=
          gravity * ClampF(object.body.gravityScale, 0.0f, 100.0f) * dt;
    }

    const float invMass = 1.0f / std::max(object.body.mass, 0.0001f);
    object.body.velocity += object.body.force * invMass * dt;
    object.body.force = glm::vec3(0.0f);

    // Exponential damping is stable across different frame rates.
    const float damping = std::max(0.0f, object.body.linearDamping);
    object.body.velocity *= std::exp(-damping * dt);

    object.transform.position += object.body.velocity * dt;
  }

  // 2. Terrain collision first, so dynamic objects get a stable floor.
  for (SceneObject &object : objects) {
    if (!object.components.physics || object.body.isKinematic ||
        object.primitive == PrimitiveType::Terrain)
      continue;

    ApplyTerrainCollision(object, dt);
  }

  // 3. Several solver iterations reduce stacking/jitter compared with one
  // single pair pass. Four is a useful small-editor compromise.
  constexpr int solverIterations = 4;
  for (int iteration = 0; iteration < solverIterations; ++iteration) {
    for (size_t a = 0; a < objects.size(); ++a) {
      for (size_t b = a + 1; b < objects.size(); ++b)
        SolveRigidBodyCollision(objects[a], objects[b]);
    }
  }

  // 4. Final resting-contact cleanup.
  for (SceneObject &object : objects) {
    if (!object.components.physics || object.body.isKinematic)
      continue;

    if (object.body.grounded && std::abs(object.body.velocity.y) < 0.08f)
      object.body.velocity.y = 0.0f;
  }
}

static void UpdatePhysics(std::vector<SceneObject> &objects, float deltaTime) {
  // A fixed timestep keeps gravity and collision behavior consistent even
  // when the renderer frame rate changes.
  constexpr double fixedStep = 1.0 / 120.0;
  constexpr int maxStepsPerFrame = 16;

  gPhysicsAccumulator += static_cast<double>(ClampF(deltaTime, 0.0f, 0.25f));
  gPhysicsAccumulator =
      std::min(gPhysicsAccumulator, fixedStep * maxStepsPerFrame);

  int steps = 0;
  while (gPhysicsAccumulator >= fixedStep && steps < maxStepsPerFrame) {
    SimulatePhysicsStep(objects, static_cast<float>(fixedStep));
    gPhysicsAccumulator -= fixedStep;
    ++steps;
  }
}

// Object spawning
static std::string MakeUniqueObjectName(const std::vector<SceneObject> &objects,
                                        const char *baseName) {
  std::string base(baseName);

  bool used = false;
  for (const SceneObject &object : objects) {
    if (object.name == base) {
      used = true;
      break;
    }
  }

  if (!used)
    return base;

  for (int number = 2;; ++number) {
    std::string candidate = base + " " + std::to_string(number);

    bool candidateUsed = false;

    for (const SceneObject &object : objects) {
      if (object.name == candidate) {
        candidateUsed = true;
        break;
      }
    }

    if (!candidateUsed)
      return candidate;
  }
}

static void SpawnObject(std::vector<SceneObject> &objects, int &selectedObject,
                        const EditorCamera &camera, PrimitiveType type) {
  SceneObject object;

  if (type == PrimitiveType::Terrain)
    return;

  object.primitive = type;
  object.name = MakeUniqueObjectName(objects, PrimitiveName(type));

  // Spawn the object a comfortable distance in front of the camera.
  // This means new objects do not pile up at the world origin.
  const float spawnDistance = 5.0f;

  object.transform.position =
      camera.position + camera.Forward() * spawnDistance;

  // Planes are centered on their origin, while the other primitives
  // are centered around their origin too. Give the plane a tiny upward
  // offset so it does not visually fight with the editor grid.
  if (type == PrimitiveType::Plane)
    object.transform.position.y -= 0.05f;

  object.transform.rotation = glm::vec3(0.0f);
  object.transform.scale = glm::vec3(1.0f);

  // Give each primitive a useful default editor color.
  switch (type) {
  case PrimitiveType::Cube:
    object.color = glm::vec3(0.35f, 0.65f, 0.95f);
    break;

  case PrimitiveType::Sphere:
    object.color = glm::vec3(0.95f, 0.45f, 0.25f);
    break;

  case PrimitiveType::Cylinder:
    object.color = glm::vec3(0.35f, 0.90f, 0.50f);
    break;

  case PrimitiveType::Cone:
    object.color = glm::vec3(0.90f, 0.70f, 0.25f);
    break;

  case PrimitiveType::Plane:
    object.color = glm::vec3(0.30f, 0.34f, 0.40f);
    break;

  case PrimitiveType::Terrain:
    object.color = glm::vec3(0.25f, 0.55f, 0.25f);
    break;
  }

  // Select the new object immediately.
  for (SceneObject &existing : objects)
    existing.selected = false;

  object.selected = true;

  objects.push_back(object);
  selectedObject = static_cast<int>(objects.size()) - 1;
  gAudio.PlayTone(520.0f, 0.05f, 0.055f);
}

// Grid

static void DrawGrid(GLuint shader, const glm::mat4 &view,
                     const glm::mat4 &projection) {
  struct GridVertex {
    glm::vec3 position;
    glm::vec3 normal;
  };

  std::vector<GridVertex> vertices;

  constexpr int SIZE = 20;

  for (int i = -SIZE; i <= SIZE; ++i) {
    vertices.push_back({{float(i), 0, -float(SIZE)}, {0, 1, 0}});

    vertices.push_back({{float(i), 0, float(SIZE)}, {0, 1, 0}});

    vertices.push_back({{-float(SIZE), 0, float(i)}, {0, 1, 0}});

    vertices.push_back({{float(SIZE), 0, float(i)}, {0, 1, 0}});
  }

  GLuint vao = 0;
  GLuint vbo = 0;

  glGenVertexArrays(1, &vao);
  glGenBuffers(1, &vbo);

  glBindVertexArray(vao);

  glBindBuffer(GL_ARRAY_BUFFER, vbo);

  glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(GridVertex),
               vertices.data(), GL_DYNAMIC_DRAW);

  glEnableVertexAttribArray(0);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(GridVertex),
                        reinterpret_cast<void *>(0));

  glEnableVertexAttribArray(1);

  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(GridVertex),
                        reinterpret_cast<void *>(sizeof(glm::vec3)));

  glUseProgram(shader);

  glm::mat4 model(1.0f);

  glUniformMatrix4fv(glGetUniformLocation(shader, "uModel"), 1, GL_FALSE,
                     glm::value_ptr(model));

  glUniformMatrix4fv(glGetUniformLocation(shader, "uView"), 1, GL_FALSE,
                     glm::value_ptr(view));

  glUniformMatrix4fv(glGetUniformLocation(shader, "uProjection"), 1, GL_FALSE,
                     glm::value_ptr(projection));

  glUniform3f(glGetUniformLocation(shader, "uColor"), 0.30f, 0.32f, 0.35f);

  // The grid uses the same shader as scene objects. Keep its camera
  // uniform consistent with the actual editor camera so specular lighting
  // does not appear to come from a fixed, invisible camera.
  glUniform3f(glGetUniformLocation(shader, "uCameraPosition"), 0.0f, 3.0f,
              8.0f);

  glUniform1f(glGetUniformLocation(shader, "uHighlight"), 0.0f);

  glDrawArrays(GL_LINES, 0, static_cast<GLsizei>(vertices.size()));

  glDeleteBuffers(1, &vbo);
  glDeleteVertexArrays(1, &vao);
}

// Scene viewport framebuffer

struct SceneFramebuffer {
  GLuint framebuffer = 0;
  GLuint colorTexture = 0;
  GLuint depthBuffer = 0;
  int width = 0;
  int height = 0;

  void Destroy() {
    if (depthBuffer)
      glDeleteRenderbuffers(1, &depthBuffer);

    if (colorTexture)
      glDeleteTextures(1, &colorTexture);

    if (framebuffer)
      glDeleteFramebuffers(1, &framebuffer);

    framebuffer = 0;
    colorTexture = 0;
    depthBuffer = 0;
    width = 0;
    height = 0;
  }

  bool Create(int newWidth, int newHeight) {
    newWidth = std::max(1, newWidth);
    newHeight = std::max(1, newHeight);

    if (framebuffer && width == newWidth && height == newHeight)
      return true;

    Destroy();

    width = newWidth;
    height = newHeight;

    glGenFramebuffers(1, &framebuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);

    glGenTextures(1, &colorTexture);
    glBindTexture(GL_TEXTURE_2D, colorTexture);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA,
                 GL_UNSIGNED_BYTE, nullptr);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                           colorTexture, 0);

    glGenRenderbuffers(1, &depthBuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, depthBuffer);

    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height);

    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT,
                              GL_RENDERBUFFER, depthBuffer);

    GLenum drawBuffers[] = {GL_COLOR_ATTACHMENT0};
    glDrawBuffers(1, drawBuffers);

    const GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);

    glBindRenderbuffer(GL_RENDERBUFFER, 0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    if (status != GL_FRAMEBUFFER_COMPLETE) {
      std::fprintf(stderr, "Scene framebuffer is incomplete: 0x%X\n",
                   static_cast<unsigned int>(status));

      Destroy();
      return false;
    }

    return true;
  }
};

// Raycasting / mouse picking
struct Ray {
  glm::vec3 origin{0.0f};
  glm::vec3 direction{0.0f, 0.0f, -1.0f};
};

static bool IntersectRayAABB(const Ray &ray, const glm::vec3 &minBounds,
                             const glm::vec3 &maxBounds, float &hitT) {
  float tMin = 0.0f;
  float tMax = 1.0e30f;

  for (int axis = 0; axis < 3; ++axis) {
    const float origin = ray.origin[axis];
    const float direction = ray.direction[axis];
    const float minValue = minBounds[axis];
    const float maxValue = maxBounds[axis];

    if (std::abs(direction) < 0.000001f) {
      if (origin < minValue || origin > maxValue)
        return false;

      continue;
    }

    float t1 = (minValue - origin) / direction;
    float t2 = (maxValue - origin) / direction;

    if (t1 > t2)
      std::swap(t1, t2);

    tMin = std::max(tMin, t1);
    tMax = std::min(tMax, t2);

    if (tMin > tMax)
      return false;
  }

  hitT = tMin;
  return true;
}

static bool IntersectRaySphere(const Ray &ray, float radius, float &hitT) {
  const float a = glm::dot(ray.direction, ray.direction);
  const float b = 2.0f * glm::dot(ray.origin, ray.direction);
  const float c = glm::dot(ray.origin, ray.origin) - radius * radius;

  const float discriminant = b * b - 4.0f * a * c;

  if (discriminant < 0.0f)
    return false;

  const float sqrtDiscriminant = std::sqrt(discriminant);

  float t0 = (-b - sqrtDiscriminant) / (2.0f * a);
  float t1 = (-b + sqrtDiscriminant) / (2.0f * a);

  if (t0 >= 0.0f) {
    hitT = t0;
    return true;
  }

  if (t1 >= 0.0f) {
    hitT = t1;
    return true;
  }

  return false;
}

static bool IntersectRayPlane(const Ray &ray, float &hitT) {
  if (std::abs(ray.direction.y) < 0.000001f)
    return false;

  const float t = -ray.origin.y / ray.direction.y;

  if (t < 0.0f)
    return false;

  const glm::vec3 hit = ray.origin + ray.direction * t;

  if (hit.x < -3.0f || hit.x > 3.0f || hit.z < -3.0f || hit.z > 3.0f) {
    return false;
  }

  hitT = t;
  return true;
}

static bool IntersectRayCylinder(const Ray &ray, float &hitT) {
  const float radius = 1.0f;
  const float minY = -1.0f;
  const float maxY = 1.0f;

  const float a =
      ray.direction.x * ray.direction.x + ray.direction.z * ray.direction.z;

  const float b =
      2.0f * (ray.origin.x * ray.direction.x + ray.origin.z * ray.direction.z);

  const float c = ray.origin.x * ray.origin.x + ray.origin.z * ray.origin.z -
                  radius * radius;

  bool found = false;
  float bestT = 1.0e30f;

  if (std::abs(a) > 0.000001f) {
    const float discriminant = b * b - 4.0f * a * c;

    if (discriminant >= 0.0f) {
      const float sqrtDiscriminant = std::sqrt(discriminant);
      const float roots[2] = {(-b - sqrtDiscriminant) / (2.0f * a),
                              (-b + sqrtDiscriminant) / (2.0f * a)};

      for (float t : roots) {
        if (t < 0.0f)
          continue;

        const float y = ray.origin.y + ray.direction.y * t;

        if (y >= minY && y <= maxY && t < bestT) {
          bestT = t;
          found = true;
        }
      }
    }
  }

  // Bottom and top caps.
  if (std::abs(ray.direction.y) > 0.000001f) {
    const float capY[2] = {minY, maxY};

    for (float y : capY) {
      const float t = (y - ray.origin.y) / ray.direction.y;

      if (t < 0.0f)
        continue;

      const float x = ray.origin.x + ray.direction.x * t;
      const float z = ray.origin.z + ray.direction.z * t;

      if (x * x + z * z <= radius * radius && t < bestT) {
        bestT = t;
        found = true;
      }
    }
  }

  if (!found)
    return false;

  hitT = bestT;
  return true;
}

static bool IntersectRayCone(const Ray &ray, float &hitT) {
  // Local cone:
  // bottom y = -1, radius = 1
  // top    y =  1, radius = 0
  const float minY = -1.0f;
  const float maxY = 1.0f;

  const float a = ray.direction.x * ray.direction.x +
                  ray.direction.z * ray.direction.z -
                  0.25f * ray.direction.y * ray.direction.y;

  const float oneMinusOriginY = 1.0f - ray.origin.y;

  const float b =
      2.0f * (ray.origin.x * ray.direction.x + ray.origin.z * ray.direction.z) +
      0.5f * oneMinusOriginY * ray.direction.y;

  const float c = ray.origin.x * ray.origin.x + ray.origin.z * ray.origin.z -
                  0.25f * oneMinusOriginY * oneMinusOriginY;

  bool found = false;
  float bestT = 1.0e30f;

  if (std::abs(a) > 0.000001f) {
    const float discriminant = b * b - 4.0f * a * c;

    if (discriminant >= 0.0f) {
      const float sqrtDiscriminant = std::sqrt(discriminant);
      const float roots[2] = {(-b - sqrtDiscriminant) / (2.0f * a),
                              (-b + sqrtDiscriminant) / (2.0f * a)};

      for (float t : roots) {
        if (t < 0.0f)
          continue;

        const float y = ray.origin.y + ray.direction.y * t;

        if (y >= minY && y <= maxY && t < bestT) {
          bestT = t;
          found = true;
        }
      }
    }
  } else if (std::abs(b) > 0.000001f) {
    const float t = -c / b;

    if (t >= 0.0f) {
      const float y = ray.origin.y + ray.direction.y * t;

      if (y >= minY && y <= maxY) {
        bestT = t;
        found = true;
      }
    }
  }

  // Bottom cap.
  if (std::abs(ray.direction.y) > 0.000001f) {
    const float t = (minY - ray.origin.y) / ray.direction.y;

    if (t >= 0.0f) {
      const float x = ray.origin.x + ray.direction.x * t;
      const float z = ray.origin.z + ray.direction.z * t;

      if (x * x + z * z <= 1.0f && t < bestT) {
        bestT = t;
        found = true;
      }
    }
  }

  if (!found)
    return false;

  hitT = bestT;
  return true;
}

static Ray MakeMouseRay(const ImVec2 &mousePosition,
                        const ImVec2 &viewportPosition, int viewportWidth,
                        int viewportHeight, const glm::mat4 &view,
                        const glm::mat4 &projection) {
  float localX = mousePosition.x - viewportPosition.x;

  float localY = mousePosition.y - viewportPosition.y;

  const float ndcX = (localX / static_cast<float>(viewportWidth)) * 2.0f - 1.0f;

  const float ndcY =
      1.0f - (localY / static_cast<float>(viewportHeight)) * 2.0f;

  const glm::mat4 inverseViewProjection = glm::inverse(projection * view);

  glm::vec4 nearPoint =
      inverseViewProjection * glm::vec4(ndcX, ndcY, -1.0f, 1.0f);

  glm::vec4 farPoint =
      inverseViewProjection * glm::vec4(ndcX, ndcY, 1.0f, 1.0f);

  nearPoint /= nearPoint.w;
  farPoint /= farPoint.w;

  Ray ray;

  ray.origin = glm::vec3(nearPoint);
  ray.direction = glm::normalize(glm::vec3(farPoint - nearPoint));

  return ray;
}

static bool IntersectRayTriangle(const Ray &ray, const glm::vec3 &v0,
                                 const glm::vec3 &v1, const glm::vec3 &v2,
                                 float &hitT) {
  const glm::vec3 edge1 = v1 - v0;
  const glm::vec3 edge2 = v2 - v0;
  const glm::vec3 pvec = glm::cross(ray.direction, edge2);
  const float det = glm::dot(edge1, pvec);

  // Two-sided picking. Back-face culling is a rendering concern, not a
  // reason for the editor mouse picker to stop working from below.
  if (std::abs(det) < 0.000001f)
    return false;

  const float invDet = 1.0f / det;
  const glm::vec3 tvec = ray.origin - v0;
  const float u = glm::dot(tvec, pvec) * invDet;

  if (u < 0.0f || u > 1.0f)
    return false;

  const glm::vec3 qvec = glm::cross(tvec, edge1);
  const float v = glm::dot(ray.direction, qvec) * invDet;

  if (v < 0.0f || u + v > 1.0f)
    return false;

  const float t = glm::dot(edge2, qvec) * invDet;

  if (t < 0.0f)
    return false;

  hitT = t;
  return true;
}

static float AABBHitDistance(const Ray &ray, const glm::vec3 &minBounds,
                             const glm::vec3 &maxBounds) {
  float tMin = 0.0f;
  float tMax = 1.0e30f;

  for (int axis = 0; axis < 3; ++axis) {
    const float origin = ray.origin[axis];
    const float direction = ray.direction[axis];

    if (std::abs(direction) < 0.000001f) {
      if (origin < minBounds[axis] || origin > maxBounds[axis])
        return -1.0f;
      continue;
    }

    const float inv = 1.0f / direction;
    float t1 = (minBounds[axis] - origin) * inv;
    float t2 = (maxBounds[axis] - origin) * inv;

    if (t1 > t2)
      std::swap(t1, t2);

    tMin = std::max(tMin, t1);
    tMax = std::min(tMax, t2);

    if (tMin > tMax)
      return -1.0f;
  }

  return tMin;
}

static bool IntersectRayWorldTerrain(const Ray &ray, float &hitT) {
  bool found = false;
  float bestT = 1.0e30f;

  for (const WorldTerrainChunk &chunk : gWorldChunks) {
    if (AABBHitDistance(ray, chunk.boundsMin, chunk.boundsMax) < 0.0f)
      continue;

    const int N = chunk.resolution;
    if (N < 2 || chunk.positions.size() !=
                     static_cast<size_t>(N) * static_cast<size_t>(N))
      continue;

    auto Index = [N](int x, int z) -> size_t {
      return static_cast<size_t>(z) * static_cast<size_t>(N) +
             static_cast<size_t>(x);
    };

    for (int z = 0; z < N - 1; ++z) {
      for (int x = 0; x < N - 1; ++x) {
        const glm::vec3 a = chunk.worldOrigin + chunk.positions[Index(x, z)];
        const glm::vec3 b =
            chunk.worldOrigin + chunk.positions[Index(x + 1, z)];
        const glm::vec3 c =
            chunk.worldOrigin + chunk.positions[Index(x + 1, z + 1)];
        const glm::vec3 d =
            chunk.worldOrigin + chunk.positions[Index(x, z + 1)];

        float t = 0.0f;

        if (IntersectRayTriangle(ray, a, c, b, t) && t < bestT) {
          bestT = t;
          found = true;
        }

        if (IntersectRayTriangle(ray, a, d, c, t) && t < bestT) {
          bestT = t;
          found = true;
        }
      }
    }
  }

  if (!found)
    return false;

  hitT = bestT;
  return true;
}

static bool RaycastObject(const SceneObject &object, const Ray &worldRay,
                          float &worldDistance) {
  if (!object.visible || !object.components.meshRenderer ||
      !object.components.raycastTarget) {
    return false;
  }

  if (object.primitive == PrimitiveType::Terrain) {
    return IntersectRayWorldTerrain(worldRay, worldDistance);
  }

  const glm::mat4 model = object.transform.Matrix();
  const glm::mat4 inverseModel = glm::inverse(model);

  Ray localRay;

  localRay.origin = glm::vec3(inverseModel * glm::vec4(worldRay.origin, 1.0f));

  localRay.direction = glm::normalize(
      glm::vec3(inverseModel * glm::vec4(worldRay.direction, 0.0f)));

  float localT = 0.0f;
  bool hit = false;

  switch (object.primitive) {
  case PrimitiveType::Cube: {
    hit = IntersectRayAABB(localRay, glm::vec3(-1.0f), glm::vec3(1.0f), localT);
    break;
  }

  case PrimitiveType::Sphere: {
    hit = IntersectRaySphere(localRay, 1.0f, localT);
    break;
  }

  case PrimitiveType::Cylinder: {
    hit = IntersectRayCylinder(localRay, localT);
    break;
  }

  case PrimitiveType::Cone: {
    hit = IntersectRayCone(localRay, localT);
    break;
  }

  case PrimitiveType::Plane: {
    hit = IntersectRayPlane(localRay, localT);
    break;
  }

  case PrimitiveType::Terrain: {
    hit = false;
    break;
  }
  }

  if (!hit)
    return false;

  const glm::vec3 localHit = localRay.origin + localRay.direction * localT;

  const glm::vec3 worldHit = glm::vec3(model * glm::vec4(localHit, 1.0f));

  const float distanceAlongWorldRay =
      glm::dot(worldHit - worldRay.origin, worldRay.direction);

  if (distanceAlongWorldRay < 0.0f)
    return false;

  worldDistance = distanceAlongWorldRay;
  return true;
}

static int RaycastScene(const std::vector<SceneObject> &objects, const Ray &ray,
                        float &closestDistance) {
  int closestObject = -1;
  closestDistance = 1.0e30f;

  for (int i = 0; i < static_cast<int>(objects.size()); ++i) {
    float distance = 0.0f;

    if (RaycastObject(objects[i], ray, distance) &&
        distance < closestDistance) {
      closestDistance = distance;
      closestObject = i;
    }
  }

  return closestObject;
}

// Transform gizmos

enum class GizmoMode { Move, Rotate, Scale };

enum class GizmoAxis { None, X, Y, Z };

struct GizmoState {
  GizmoMode mode = GizmoMode::Move;
  GizmoAxis hotAxis = GizmoAxis::None;
  GizmoAxis activeAxis = GizmoAxis::None;
  bool dragging = false;
  bool localSpace = false;
  bool snapping = false;
  float moveSnap = 0.5f;
  float rotateSnap = 15.0f;
  float scaleSnap = 0.1f;
  glm::vec3 dragStartPosition{0.0f};
  glm::vec3 dragStartRotation{0.0f};
  glm::vec3 dragStartScale{1.0f};
  glm::vec3 dragStartHit{0.0f};
  glm::vec3 dragStartAxisWorld{1.0f, 0.0f, 0.0f};
  glm::vec3 dragStartRotateVector{1.0f, 0.0f, 0.0f};
};

static GizmoState gGizmo;

static glm::vec3 GizmoAxisVector(GizmoAxis axis) {
  switch (axis) {
  case GizmoAxis::X:
    return glm::vec3(1, 0, 0);
  case GizmoAxis::Y:
    return glm::vec3(0, 1, 0);
  case GizmoAxis::Z:
    return glm::vec3(0, 0, 1);
  default:
    return glm::vec3(0);
  }
}

static bool ProjectWorldToViewport(const glm::vec3 &world,
                                   const glm::mat4 &view,
                                   const glm::mat4 &projection,
                                   const ImVec2 &viewportPosition,
                                   int viewportWidth, int viewportHeight,
                                   ImVec2 &screen) {
  glm::vec4 clip = projection * view * glm::vec4(world, 1.0f);
  if (clip.w <= 0.0001f)
    return false;

  glm::vec3 ndc = glm::vec3(clip) / clip.w;
  if (ndc.z < -1.0f || ndc.z > 1.0f)
    return false;

  screen.x = viewportPosition.x +
             (ndc.x * 0.5f + 0.5f) * static_cast<float>(viewportWidth);
  screen.y = viewportPosition.y + (1.0f - (ndc.y * 0.5f + 0.5f)) *
                                      static_cast<float>(viewportHeight);
  return true;
}

static float DistancePointToSegment2D(const ImVec2 &p, const ImVec2 &a,
                                      const ImVec2 &b, float &segmentT) {
  const ImVec2 ab(b.x - a.x, b.y - a.y);
  const float ab2 = ab.x * ab.x + ab.y * ab.y;
  if (ab2 <= 0.0001f) {
    segmentT = 0.0f;
    const float dx = p.x - a.x;
    const float dy = p.y - a.y;
    return std::sqrt(dx * dx + dy * dy);
  }

  segmentT =
      ClampF(((p.x - a.x) * ab.x + (p.y - a.y) * ab.y) / ab2, 0.0f, 1.0f);

  const ImVec2 q(a.x + ab.x * segmentT, a.y + ab.y * segmentT);
  const float dx = p.x - q.x;
  const float dy = p.y - q.y;
  return std::sqrt(dx * dx + dy * dy);
}

static bool IntersectRayPlanePoint(const Ray &ray, const glm::vec3 &point,
                                   const glm::vec3 &normal,
                                   glm::vec3 &hitPoint) {
  const float denominator = glm::dot(ray.direction, normal);
  if (std::abs(denominator) < 0.00001f)
    return false;

  const float t = glm::dot(point - ray.origin, normal) / denominator;
  if (t < 0.0f)
    return false;

  hitPoint = ray.origin + ray.direction * t;
  return true;
}

static glm::vec3 GizmoWorldAxis(const Transform &transform, GizmoAxis axis,
                                bool localSpace) {
  const glm::vec3 worldAxis = GizmoAxisVector(axis);
  if (!localSpace)
    return worldAxis;

  glm::vec3 transformed =
      glm::vec3(transform.RotationMatrix() * glm::vec4(worldAxis, 0.0f));
  if (glm::dot(transformed, transformed) < 0.000001f)
    return worldAxis;
  return glm::normalize(transformed);
}

static GizmoAxis PickGizmoAxis(const ImVec2 &mouse, const Transform &transform,
                               const glm::mat4 &view,
                               const glm::mat4 &projection,
                               const ImVec2 &viewportPosition,
                               int viewportWidth, int viewportHeight,
                               GizmoMode mode) {
  const glm::vec3 objectPosition = transform.position;
  ImVec2 center;
  if (!ProjectWorldToViewport(objectPosition, view, projection,
                              viewportPosition, viewportWidth, viewportHeight,
                              center))
    return GizmoAxis::None;

  const glm::vec3 cameraPosition = glm::vec3(glm::inverse(view)[3]);
  const float cameraDistance = glm::length(objectPosition - cameraPosition);
  const float length = ClampF(cameraDistance * 0.18f, 1.5f, 7.0f);

  if (mode == GizmoMode::Move || mode == GizmoMode::Scale) {
    GizmoAxis best = GizmoAxis::None;
    float bestDistance = 20.0f;
    const GizmoAxis axes[] = {GizmoAxis::X, GizmoAxis::Y, GizmoAxis::Z};
    for (GizmoAxis axis : axes) {
      const glm::vec3 axisWorld =
          GizmoWorldAxis(transform, axis, gGizmo.localSpace);
      ImVec2 end;
      if (!ProjectWorldToViewport(objectPosition + axisWorld * length, view,
                                  projection, viewportPosition, viewportWidth,
                                  viewportHeight, end))
        continue;
      float t = 0.0f;
      const float distance = DistancePointToSegment2D(mouse, center, end, t);
      if (distance < bestDistance) {
        bestDistance = distance;
        best = axis;
      }
    }
    return best;
  }

  GizmoAxis best = GizmoAxis::None;
  float bestDistance = 11.0f;
  const GizmoAxis axes[] = {GizmoAxis::X, GizmoAxis::Y, GizmoAxis::Z};
  for (GizmoAxis axis : axes) {
    const glm::vec3 normal = GizmoWorldAxis(transform, axis, gGizmo.localSpace);
    glm::vec3 u = glm::normalize(glm::cross(normal, std::abs(normal.y) < 0.95f
                                                        ? glm::vec3(0, 1, 0)
                                                        : glm::vec3(1, 0, 0)));
    glm::vec3 v = glm::normalize(glm::cross(normal, u));
    ImVec2 previous;
    bool havePrevious = false;
    for (int i = 0; i <= 64; ++i) {
      const float a = (2.0f * PI * static_cast<float>(i)) / 64.0f;
      ImVec2 point;
      if (!ProjectWorldToViewport(
              objectPosition + (u * std::cos(a) + v * std::sin(a)) * length,
              view, projection, viewportPosition, viewportWidth, viewportHeight,
              point))
        continue;
      if (havePrevious) {
        float t = 0.0f;
        const float distance =
            DistancePointToSegment2D(mouse, previous, point, t);
        if (distance < bestDistance) {
          bestDistance = distance;
          best = axis;
        }
      }
      previous = point;
      havePrevious = true;
    }
  }
  return best;
}

static bool BeginGizmoDrag(const Ray &mouseRay, const Transform &transform,
                           const EditorCamera &camera) {
  gGizmo.dragging = false;
  gGizmo.activeAxis = GizmoAxis::None;
  if (gGizmo.hotAxis == GizmoAxis::None)
    return false;

  gGizmo.activeAxis = gGizmo.hotAxis;
  gGizmo.dragStartPosition = transform.position;
  gGizmo.dragStartRotation = transform.rotation;
  gGizmo.dragStartScale = transform.scale;
  gGizmo.dragStartAxisWorld =
      GizmoWorldAxis(transform, gGizmo.activeAxis, gGizmo.localSpace);

  // Rotation must be measured on a plane perpendicular to the selected
  // axis. Move/scale instead use a camera-facing plane that contains it.
  glm::vec3 planeNormal;
  if (gGizmo.mode == GizmoMode::Rotate) {
    planeNormal = gGizmo.dragStartAxisWorld;
  } else {
    planeNormal = glm::cross(gGizmo.dragStartAxisWorld, camera.Forward());
    if (glm::dot(planeNormal, planeNormal) < 0.000001f)
      planeNormal = glm::cross(gGizmo.dragStartAxisWorld, camera.Right());
  }
  planeNormal = glm::normalize(planeNormal);

  if (!IntersectRayPlanePoint(mouseRay, transform.position, planeNormal,
                              gGizmo.dragStartHit))
    return false;

  glm::vec3 projected = gGizmo.dragStartHit - transform.position;
  projected -= planeNormal * glm::dot(projected, planeNormal);
  if (glm::dot(projected, projected) < 0.000001f)
    projected = glm::cross(planeNormal, camera.Forward());
  gGizmo.dragStartRotateVector = glm::normalize(projected);
  gGizmo.dragging = true;
  return true;
}

static void DrawGizmo(GLuint gizmoShader, const glm::mat4 &view,
                      const glm::mat4 &projection, const Transform &transform,
                      float cameraDistance, GizmoMode mode) {
  const glm::vec3 position = transform.position;
  const float length = ClampF(cameraDistance * 0.18f, 1.5f, 7.0f);
  const GizmoAxis axes[] = {GizmoAxis::X, GizmoAxis::Y, GizmoAxis::Z};
  const glm::vec3 colors[] = {glm::vec3(0.95f, 0.20f, 0.20f),
                              glm::vec3(0.20f, 0.95f, 0.25f),
                              glm::vec3(0.25f, 0.50f, 1.00f)};

  glUseProgram(gizmoShader);
  glUniformMatrix4fv(glGetUniformLocation(gizmoShader, "uView"), 1, GL_FALSE,
                     glm::value_ptr(view));
  glUniformMatrix4fv(glGetUniformLocation(gizmoShader, "uProjection"), 1,
                     GL_FALSE, glm::value_ptr(projection));

  glDisable(GL_DEPTH_TEST);
  glLineWidth(3.0f);

  std::vector<glm::vec3> lineVertices;

  if (mode == GizmoMode::Move || mode == GizmoMode::Scale) {
    for (int i = 0; i < 3; ++i) {
      const GizmoAxis axis = axes[i];
      const glm::vec3 end =
          position +
          GizmoWorldAxis(transform, axis, gGizmo.localSpace) * length;
      lineVertices = {position, end};

      GLuint vao = 0, vbo = 0;
      glGenVertexArrays(1, &vao);
      glGenBuffers(1, &vbo);
      glBindVertexArray(vao);
      glBindBuffer(GL_ARRAY_BUFFER, vbo);
      glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec3) * 2, lineVertices.data(),
                   GL_STREAM_DRAW);
      glEnableVertexAttribArray(0);
      glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3),
                            nullptr);

      glm::vec3 color = colors[i];
      if (axis == gGizmo.hotAxis || axis == gGizmo.activeAxis)
        color = glm::vec3(1.0f);
      glUniform3fv(glGetUniformLocation(gizmoShader, "uColor"), 1,
                   glm::value_ptr(color));
      glDrawArrays(GL_LINES, 0, 2);

      // Give each handle a visible end-cap so the user can tell where
      // the draggable axis ends. Move uses an arrowhead; Scale uses a
      // small wire cube. Picking still uses the same projected axis.
      const glm::vec3 direction = glm::normalize(end - position);
      glm::vec3 sideA = glm::cross(direction, glm::vec3(0.0f, 1.0f, 0.0f));
      if (glm::dot(sideA, sideA) < 0.0001f)
        sideA = glm::cross(direction, glm::vec3(1.0f, 0.0f, 0.0f));
      sideA = glm::normalize(sideA);
      const glm::vec3 sideB = glm::normalize(glm::cross(direction, sideA));
      const float capSize = std::max(0.10f, length * 0.075f);
      std::vector<glm::vec3> capLines;

      if (mode == GizmoMode::Move) {
        const glm::vec3 base = end - direction * capSize * 1.8f;
        const glm::vec3 p0 = base + sideA * capSize;
        const glm::vec3 p1 = base - sideA * capSize;
        const glm::vec3 p2 = base + sideB * capSize;
        const glm::vec3 p3 = base - sideB * capSize;
        capLines = {end, p0, end, p1, end, p2, end, p3,
                    p0,  p2, p2,  p1, p1,  p3, p3,  p0};
      } else {
        const glm::vec3 a = sideA * capSize;
        const glm::vec3 b = sideB * capSize;
        const glm::vec3 c = direction * capSize;
        const glm::vec3 corners[8] = {
            end - a - b - c, end + a - b - c, end + a + b - c, end - a + b - c,
            end - a - b + c, end + a - b + c, end + a + b + c, end - a + b + c};
        const int edges[24] = {0, 1, 1, 2, 2, 3, 3, 0, 4, 5, 5, 6,
                               6, 7, 7, 4, 0, 4, 1, 5, 2, 6, 3, 7};
        for (int edge = 0; edge < 24; ++edge)
          capLines.push_back(corners[edges[edge]]);
      }

      if (!capLines.empty()) {
        glBufferData(GL_ARRAY_BUFFER, capLines.size() * sizeof(glm::vec3),
                     capLines.data(), GL_STREAM_DRAW);
        glDrawArrays(GL_LINES, 0, static_cast<GLsizei>(capLines.size()));
      }

      glDeleteBuffers(1, &vbo);
      glDeleteVertexArrays(1, &vao);
    }
  } else {
    const int segments = 64;
    for (int i = 0; i < 3; ++i) {
      glm::vec3 u(0), v(0);
      const glm::vec3 normal =
          GizmoWorldAxis(transform, axes[i], gGizmo.localSpace);
      u = glm::normalize(glm::cross(normal, std::abs(normal.y) < 0.95f
                                                ? glm::vec3(0, 1, 0)
                                                : glm::vec3(1, 0, 0)));
      v = glm::normalize(glm::cross(normal, u));

      lineVertices.clear();
      lineVertices.reserve(segments + 1);
      for (int s = 0; s <= segments; ++s) {
        const float a =
            (2.0f * PI * static_cast<float>(s)) / static_cast<float>(segments);
        lineVertices.push_back(position +
                               (u * std::cos(a) + v * std::sin(a)) * length);
      }

      GLuint vao = 0, vbo = 0;
      glGenVertexArrays(1, &vao);
      glGenBuffers(1, &vbo);
      glBindVertexArray(vao);
      glBindBuffer(GL_ARRAY_BUFFER, vbo);
      glBufferData(GL_ARRAY_BUFFER, lineVertices.size() * sizeof(glm::vec3),
                   lineVertices.data(), GL_STREAM_DRAW);
      glEnableVertexAttribArray(0);
      glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3),
                            nullptr);

      glm::vec3 color = colors[i];
      if (axes[i] == gGizmo.hotAxis || axes[i] == gGizmo.activeAxis)
        color = glm::vec3(1.0f);
      glUniform3fv(glGetUniformLocation(gizmoShader, "uColor"), 1,
                   glm::value_ptr(color));
      glDrawArrays(GL_LINE_STRIP, 0, static_cast<GLsizei>(lineVertices.size()));

      glDeleteBuffers(1, &vbo);
      glDeleteVertexArrays(1, &vao);
    }
  }

  glLineWidth(1.0f);
  glEnable(GL_DEPTH_TEST);
}

static void DrawHitboxDebug(GLuint lineShader, const glm::mat4 &view,
                            const glm::mat4 &projection,
                            const SceneObject &object) {
  if (!object.components.hitbox || !object.visible ||
      object.primitive == PrimitiveType::Terrain)
    return;

  glm::vec3 minBounds, maxBounds;
  GetWorldAABB(object, minBounds, maxBounds);

  std::vector<glm::vec3> vertices;
  if (object.body.autoHitbox && object.primitive != PrimitiveType::Plane) {
    // Draw triangles' unique edges *after the same model matrix* used by
    // OpenGL and physics, including rotations and nonuniform scaling.
    const CollisionMeshCPU &mesh = GetCollisionMesh(object.primitive);
    const glm::mat4 model = object.transform.Matrix();
    vertices.reserve(mesh.edges.size() * 2);
    for (const auto &e : mesh.edges) {
      vertices.push_back(
          glm::vec3(model * glm::vec4(mesh.vertices[e.first], 1.0f)));
      vertices.push_back(
          glm::vec3(model * glm::vec4(mesh.vertices[e.second], 1.0f)));
    }
  } else {
    // Manual collider debug: draw the transformed corners of the user
    // box. Previously this incorrectly drew the world-axis-aligned AABB.
    const glm::vec3 &lo = object.body.hitboxMin;
    const glm::vec3 &hi = object.body.hitboxMax;
    glm::vec3 p[8];
    const glm::mat4 model = object.transform.Matrix();
    for (int i = 0; i < 8; ++i)
      p[i] = glm::vec3(model * glm::vec4(glm::vec3((i & 1) ? hi.x : lo.x,
                                                   (i & 2) ? hi.y : lo.y,
                                                   (i & 4) ? hi.z : lo.z),
                                         1.0f));
    const int lines[24] = {0, 1, 1, 3, 3, 2, 2, 0, 4, 5, 5, 7,
                           7, 6, 6, 4, 0, 4, 1, 5, 2, 6, 3, 7};
    vertices.reserve(24);
    for (int k = 0; k < 24; ++k)
      vertices.push_back(p[lines[k]]);
  }

  glUseProgram(lineShader);
  glUniformMatrix4fv(glGetUniformLocation(lineShader, "uView"), 1, GL_FALSE,
                     glm::value_ptr(view));
  glUniformMatrix4fv(glGetUniformLocation(lineShader, "uProjection"), 1,
                     GL_FALSE, glm::value_ptr(projection));
  glUniform3f(glGetUniformLocation(lineShader, "uColor"), 0.15f, 0.85f, 1.0f);
  glDisable(GL_DEPTH_TEST);
  glLineWidth(1.5f);

  GLuint vao = 0, vbo = 0;
  glGenVertexArrays(1, &vao);
  glGenBuffers(1, &vbo);
  glBindVertexArray(vao);
  glBindBuffer(GL_ARRAY_BUFFER, vbo);
  glBufferData(GL_ARRAY_BUFFER,
               static_cast<GLsizeiptr>(vertices.size() * sizeof(glm::vec3)),
               vertices.data(), GL_STREAM_DRAW);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), nullptr);
  glDrawArrays(GL_LINES, 0, static_cast<GLsizei>(vertices.size()));
  glDeleteBuffers(1, &vbo);
  glDeleteVertexArrays(1, &vao);
  glLineWidth(1.0f);
  glEnable(GL_DEPTH_TEST);
}

static void ResetObjectTransform(SceneObject &object) {
  object.transform.position = glm::vec3(0.0f);
  object.transform.rotation = glm::vec3(0.0f);
  object.transform.scale = glm::vec3(1.0f);
  object.body.velocity = glm::vec3(0.0f);
  object.body.grounded = false;
  RefreshAutoPhysics(object);
}

static bool DrawUnityTransform(SceneObject &object) {
  bool changed = false;
  ImGui::PushID("TransformEditor");
  changed |= ImGui::DragFloat3(
      "Position", glm::value_ptr(object.transform.position), 0.10f);
  changed |= ImGui::DragFloat3(
      "Rotation", glm::value_ptr(object.transform.rotation), 0.75f);
  changed |= ImGui::DragFloat3("Scale", glm::value_ptr(object.transform.scale),
                               0.05f, 0.05f, 1000.0f);

  object.transform.scale = glm::max(object.transform.scale, glm::vec3(0.05f));
  auto NormalizeAngle = [](float &value) {
    while (value > 180.0f)
      value -= 360.0f;
    while (value < -180.0f)
      value += 360.0f;
  };
  NormalizeAngle(object.transform.rotation.x);
  NormalizeAngle(object.transform.rotation.y);
  NormalizeAngle(object.transform.rotation.z);

  if (ImGui::Button("Reset Transform")) {
    ResetObjectTransform(object);
    changed = true;
  }
  ImGui::SameLine();
  if (ImGui::Button("Reset Rotation")) {
    object.transform.rotation = glm::vec3(0.0f);
    changed = true;
  }

  ImGui::PopID();
  return changed;
}

struct PlayModeState {
  bool playing = false;
  int activeCameraObject = -1;
  // Snapshot the complete scene, not just transforms. Runtime spawning,
  // destruction, component edits and physics changes must be temporary.
  std::vector<SceneObject> savedObjects;
  std::unordered_map<long long, TerrainCellEdit> savedTerrainEdits;
  std::vector<std::vector<TerrainEditChange>> savedTerrainUndo;
  std::vector<std::vector<TerrainEditChange>> savedTerrainRedo;
  std::vector<Sprite> savedSprites;
  std::vector<Object3D> savedStudioObjects;
  std::vector<Projectile3D> savedProjectiles;
  GameplayRuntime savedGameplay;
  std::vector<TrailInstance> savedTrails;
  FirstPersonCamera savedFirstPersonCamera;
  CameraFollowSettings savedCameraFollow;
  int savedSelected2D = -1;
  int savedSelected3D = -1;
  int savedActiveCamera3D = -1;
};

static PlayModeState gPlayMode;
// SDL relative mouse motion for the original Add Camera scene system.
static glm::vec2 gSceneFirstPersonMouseDelta{0.0f, 0.0f};

static void UpdateSceneCameraControllers(std::vector<SceneObject> &objects,
                                         float dt) {
  if (!gPlayMode.playing || gPlayMode.activeCameraObject < 0 ||
      gPlayMode.activeCameraObject >= static_cast<int>(objects.size()))
    return;
  SceneObject &cameraObject = objects[gPlayMode.activeCameraObject];
  if (!cameraObject.isCamera || !cameraObject.camera.enabled)
    return;
  CameraComponent &camera = cameraObject.camera;
  if (camera.controller == CameraControllerType::Manual)
    return;

  int targetIndex = FindSceneObjectByName(objects, camera.targetObject);
  if (targetIndex < 0 && camera.controller != CameraControllerType::Cinematic)
    return;
  const glm::vec3 target = targetIndex >= 0
                               ? objects[targetIndex].transform.position
                               : glm::vec3(0.0f);

  if (camera.controller == CameraControllerType::FirstPerson) {
    cameraObject.transform.position =
        target + glm::vec3(0.0f, camera.lookHeight + 0.7f, 0.0f);
  } else if (camera.controller == CameraControllerType::ThirdPerson) {
    const float yaw = glm::radians(camera.orbitYaw);
    const float pitch =
        glm::radians(std::clamp(camera.orbitPitch, -75.0f, 75.0f));
    const glm::vec3 orbit(std::sin(yaw) * std::cos(pitch), std::sin(pitch),
                          std::cos(yaw) * std::cos(pitch));
    const glm::vec3 wanted = target +
                             glm::vec3(0.0f, camera.followHeight, 0.0f) +
                             orbit * camera.followDistance;
    const float blend = 1.0f - std::exp(-std::max(0.01f, camera.smoothing) *
                                        std::max(0.0f, dt));
    cameraObject.transform.position =
        glm::mix(cameraObject.transform.position, wanted, blend);
    if (camera.lookAtTarget) {
      const glm::vec3 d = target + glm::vec3(0.0f, camera.lookHeight, 0.0f) -
                          cameraObject.transform.position;
      if (glm::length(d) > 0.001f) {
        const glm::vec3 direction = glm::normalize(d);
        const float viewYaw =
            glm::degrees(std::atan2(direction.z, direction.x));
        const float viewPitch =
            glm::degrees(std::asin(std::clamp(direction.y, -1.0f, 1.0f)));
        cameraObject.transform.rotation.y = -viewYaw - 90.0f;
        cameraObject.transform.rotation.x = -viewPitch;
      }
    }
  } else if (camera.controller == CameraControllerType::Cinematic) {
    camera.cinematicTime = std::min(camera.cinematicTime + std::max(0.0f, dt),
                                    std::max(0.1f, camera.cinematicDuration));
    const float t0 = std::clamp(camera.cinematicTime /
                                    std::max(0.1f, camera.cinematicDuration),
                                0.0f, 1.0f);
    const float t = t0 * t0 * (3.0f - 2.0f * t0);
    cameraObject.transform.position =
        glm::mix(camera.cinematicStart, camera.cinematicEnd, t);
    if (camera.lookAtTarget && targetIndex >= 0) {
      const glm::vec3 d = target + glm::vec3(0.0f, camera.lookHeight, 0.0f) -
                          cameraObject.transform.position;
      if (glm::length(d) > 0.001f) {
        const glm::vec3 direction = glm::normalize(d);
        cameraObject.transform.rotation.y =
            -glm::degrees(std::atan2(direction.z, direction.x)) - 90.0f;
        cameraObject.transform.rotation.x =
            -glm::degrees(std::asin(std::clamp(direction.y, -1.0f, 1.0f)));
      }
    }
  }
}

static void ResetPhysics2DWorld() {
  gPhysics2DAccumulator = 0.0;
  gPhysics2D.clear();
  gPhysics2DSelected = -1;

  auto floor = MakePhysics2DBox("2D Floor", {0.0f, -6.0f}, {12.0f, 0.5f}, true);
  floor.color = glm::vec3(0.30f, 0.38f, 0.48f);
  gPhysics2D.push_back(floor);

  auto leftWall =
      MakePhysics2DBox("2D Left Wall", {-11.5f, 0.0f}, {0.5f, 6.5f}, true);
  leftWall.color = glm::vec3(0.30f, 0.38f, 0.48f);
  gPhysics2D.push_back(leftWall);

  auto rightWall =
      MakePhysics2DBox("2D Right Wall", {11.5f, 0.0f}, {0.5f, 6.5f}, true);
  rightWall.color = glm::vec3(0.30f, 0.38f, 0.48f);
  gPhysics2D.push_back(rightWall);

  auto box = MakePhysics2DBox("2D Box", {0.0f, 3.0f}, {0.9f, 0.9f});
  box.body.restitution = 0.35f;
  box.color = glm::vec3(0.85f, 0.55f, 0.30f);
  gPhysics2D.push_back(box);

  auto ball = MakePhysics2DCircle("2D Ball", {2.5f, 4.5f}, 0.65f);
  ball.body.restitution = 0.70f;
  ball.color = glm::vec3(0.35f, 0.75f, 0.95f);
  gPhysics2D.push_back(ball);
}

static void EnterPlayMode(std::vector<SceneObject> &objects, Studio &studio) {
  if (gPlayMode.playing)
    return;

  // Preserve the camera explicitly chosen with "Set As Active Play Camera".
  const int requestedActiveCamera = gPlayMode.activeCameraObject;

  gPlayMode.savedObjects = objects;
  gPlayMode.savedTerrainEdits = gTerrainEdits;
  gPlayMode.savedTerrainUndo = gTerrainUndo;
  gPlayMode.savedTerrainRedo = gTerrainRedo;
  gPlayMode.savedSprites = studio.sprites;
  gPlayMode.savedStudioObjects = studio.objects;
  gPlayMode.savedProjectiles = studio.projectiles;
  gPlayMode.savedGameplay = studio.gameplay;
  gPlayMode.savedTrails = studio.trails;
  gPlayMode.savedFirstPersonCamera = studio.firstPersonCamera;
  gPlayMode.savedCameraFollow = studio.cameraFollow;
  gPlayMode.savedSelected2D = studio.selected2D;
  gPlayMode.savedSelected3D = studio.selected3D;
  gPlayMode.savedActiveCamera3D = studio.activeCamera3D;

  // A runtime session starts with a clean physics clock. Editor sculpting
  // is locked while playing, but keep its data in the snapshot as a safety net.
  gTerrainLastBrushPoint = glm::vec3(1.0e20f);
  ResetPhysicsClock();
  gPlayMode.playing = true;
  gSceneFirstPersonMouseDelta = glm::vec2(0.0f);
  gGizmo.dragging = false;
  gGizmo.hotAxis = GizmoAxis::None;
  gGizmo.activeAxis = GizmoAxis::None;
  gTerrainBrushEnabled = false;
  gPlayMode.activeCameraObject = -1;
  if (requestedActiveCamera >= 0 &&
      requestedActiveCamera < static_cast<int>(objects.size()) &&
      objects[requestedActiveCamera].isCamera &&
      objects[requestedActiveCamera].camera.enabled) {
    gPlayMode.activeCameraObject = requestedActiveCamera;
    objects[requestedActiveCamera].camera.cinematicTime = 0.0f;
  } else {
    for (int i = 0; i < static_cast<int>(objects.size()); ++i) {
      if (objects[i].isCamera && objects[i].camera.enabled) {
        gPlayMode.activeCameraObject = i;
        objects[i].camera.cinematicTime = 0.0f;
        break;
      }
    }
  }
}

static void ExitPlayMode(std::vector<SceneObject> &objects, Studio &studio) {
  if (!gPlayMode.playing)
    return;

  // Restore the entire editor scene. This also removes objects spawned at
  // runtime and brings back objects destroyed by runtime behaviours.
  objects = gPlayMode.savedObjects;
  gTerrainEdits = gPlayMode.savedTerrainEdits;
  gTerrainUndo = gPlayMode.savedTerrainUndo;
  gTerrainRedo = gPlayMode.savedTerrainRedo;
  studio.sprites = gPlayMode.savedSprites;
  studio.objects = gPlayMode.savedStudioObjects;
  studio.projectiles = gPlayMode.savedProjectiles;
  studio.gameplay = gPlayMode.savedGameplay;
  studio.trails = gPlayMode.savedTrails;
  studio.firstPersonCamera = gPlayMode.savedFirstPersonCamera;
  studio.cameraFollow = gPlayMode.savedCameraFollow;
  studio.selected2D = gPlayMode.savedSelected2D;
  studio.selected3D = gPlayMode.savedSelected3D;
  studio.activeCamera3D = gPlayMode.savedActiveCamera3D;

  gPlayMode.savedObjects.clear();
  gPlayMode.savedTerrainEdits.clear();
  gPlayMode.savedTerrainUndo.clear();
  gPlayMode.savedTerrainRedo.clear();
  gPlayMode.savedSprites.clear();
  gPlayMode.savedStudioObjects.clear();
  gPlayMode.savedProjectiles.clear();
  gPlayMode.savedGameplay.pulseOrbs.clear();
  gPlayMode.savedTrails.clear();
  gTerrainLastBrushPoint = glm::vec3(1.0e20f);
  gTerrainBrushEnabled = false;
  gPlayMode.activeCameraObject = -1;
  ResetPhysicsClock();
  gPlayMode.playing = false;
  gSceneFirstPersonMouseDelta = glm::vec2(0.0f);
}

static void SpawnCamera(std::vector<SceneObject> &objects, int &selectedObject,
                        const EditorCamera &editorCamera) {
  SceneObject object;
  object.name = MakeUniqueObjectName(objects, "Camera");
  object.isCamera = true;
  object.components.meshRenderer = false;
  object.components.material = false;
  object.components.light = false;
  object.components.physics = false;
  object.components.hitbox = false;
  object.components.raycastTarget = false;
  object.color = glm::vec3(0.25f, 0.75f, 1.0f);
  object.transform.position = editorCamera.position;
  object.transform.rotation =
      glm::vec3(-editorCamera.pitch, -editorCamera.yaw - 90.0f, 0.0f);

  for (SceneObject &existing : objects)
    existing.selected = false;

  object.selected = true;
  objects.push_back(object);
  selectedObject = static_cast<int>(objects.size()) - 1;
  gAudio.PlayTone(860.0f, 0.05f, 0.055f);
}

static void SpawnLight(std::vector<SceneObject> &objects, int &selectedObject,
                       const EditorCamera &editorCamera, SceneLightType type) {
  SceneObject object;
  const char *base = type == SceneLightType::Directional ? "Directional Light"
                     : type == SceneLightType::Spot      ? "Spot Light"
                                                         : "Point Light";
  object.name = MakeUniqueObjectName(objects, base);
  object.components.meshRenderer = false;
  object.components.material = false;
  object.components.light = true;
  object.components.physics = false;
  object.components.hitbox = false;
  object.components.raycastTarget = false;
  object.transform.position =
      editorCamera.position + editorCamera.Forward() * 4.0f;
  object.light.type = type;
  object.light.direction = -editorCamera.Forward();
  object.light.intensity = type == SceneLightType::Directional ? 2.0f : 24.0f;
  for (SceneObject &existing : objects)
    existing.selected = false;
  object.selected = true;
  objects.push_back(object);
  selectedObject = static_cast<int>(objects.size()) - 1;
  gAudio.PlayTone(720.0f, 0.045f, 0.05f);
}

// ------------------------------------------------------------
// Unified logic adapter + editor
// ------------------------------------------------------------

static SceneObject *FindLogicObject(std::vector<SceneObject> &objects,
                                    const std::string &name) {
  SceneObject *found = nullptr;
  for (auto &object : objects)
    if (object.name == name) {
      if (found)
        return nullptr;
      found = &object;
    }
  return found;
}
static const SceneObject *
FindLogicObject(const std::vector<SceneObject> &objects,
                const std::string &name) {
  const SceneObject *found = nullptr;
  for (const auto &object : objects)
    if (object.name == name) {
      if (found)
        return nullptr;
      found = &object;
    }
  return found;
}
static Sprite *FindLogicSprite(Studio &studio, const std::string &name) {
  Sprite *found = nullptr;
  for (auto &sprite : studio.sprites)
    if (sprite.name == name) {
      if (found)
        return nullptr;
      found = &sprite;
    }
  return found;
}
static const Sprite *FindLogicSprite(const Studio &studio,
                                     const std::string &name) {
  const Sprite *found = nullptr;
  for (const auto &sprite : studio.sprites)
    if (sprite.name == name) {
      if (found)
        return nullptr;
      found = &sprite;
    }
  return found;
}

static MyLogic::Host MakeLogicHost(std::vector<SceneObject> &objects,
                                   int &selectedObject,
                                   const EditorCamera &camera, Studio &studio) {
  using MyLogic::Domain;
  MyLogic::Host host;
  host.getPosition = [&](Domain domain, const std::string &name,
                         glm::vec3 &out) {
    if (domain == Domain::ThreeD) {
      if (auto *o = FindLogicObject(objects, name)) {
        out = o->transform.position;
        return true;
      }
      for (auto &o : studio.objects)
        if (o.name == name) {
          out = o.position;
          return true;
        }
      return false;
    }
    auto *s = FindLogicSprite(studio, name);
    if (!s)
      return false;
    out = glm::vec3(s->position, 0.0f);
    return true;
  };
  host.setPosition = [&](Domain domain, const std::string &name, glm::vec3 p) {
    if (domain == Domain::ThreeD) {
      if (auto *o = FindLogicObject(objects, name)) {
        o->transform.position = p;
        return true;
      }
      for (auto &o : studio.objects)
        if (o.name == name) {
          o.position = p;
          return true;
        }
      return false;
    }
    auto *s = FindLogicSprite(studio, name);
    if (!s)
      return false;
    s->position = {p.x, p.y};
    return true;
  };
  host.getRotation = [&](Domain domain, const std::string &name,
                         glm::vec3 &out) {
    if (domain == Domain::ThreeD) {
      if (auto *o = FindLogicObject(objects, name)) {
        out = o->transform.rotation;
        return true;
      }
      for (auto &o : studio.objects)
        if (o.name == name) {
          out = o.rotation;
          return true;
        }
      return false;
    }
    auto *s = FindLogicSprite(studio, name);
    if (!s)
      return false;
    out = {0.0f, 0.0f, glm::degrees(s->angle)};
    return true;
  };
  host.setRotation = [&](Domain domain, const std::string &name, glm::vec3 r) {
    if (domain == Domain::ThreeD) {
      if (auto *o = FindLogicObject(objects, name)) {
        o->transform.rotation = r;
        return true;
      }
      for (auto &o : studio.objects)
        if (o.name == name) {
          o.rotation = r;
          return true;
        }
      return false;
    }
    auto *s = FindLogicSprite(studio, name);
    if (!s)
      return false;
    s->angle = glm::radians(r.z);
    return true;
  };
  host.setScale = [&](Domain domain, const std::string &name, glm::vec3 scale) {
    if (domain == Domain::ThreeD) {
      if (auto *o = FindLogicObject(objects, name)) {
        o->transform.scale = glm::max(glm::abs(scale), glm::vec3(0.01f));
        return true;
      }
      for (auto &o : studio.objects)
        if (o.name == name) {
          o.scale = glm::max(glm::abs(scale), glm::vec3(0.01f));
          return true;
        }
      return false;
    }
    auto *s = FindLogicSprite(studio, name);
    if (!s)
      return false;
    s->size = glm::max(glm::abs(glm::vec2(scale.x, scale.y)), glm::vec2(1.0f));
    return true;
  };
  host.setVelocity = [&](Domain domain, const std::string &name,
                         glm::vec3 velocity) {
    if (domain == Domain::ThreeD) {
      if (auto *o = FindLogicObject(objects, name)) {
        if (!o->components.physics || o->body.isKinematic)
          return false;
        o->body.velocity = velocity;
        return true;
      }
      for (auto &o : studio.objects)
        if (o.name == name) {
          if (!o.physics.enabled || o.physics.isKinematic)
            return false;
          o.physics.velocity = velocity;
          return true;
        }
      return false;
    }
    auto *s = FindLogicSprite(studio, name);
    if (!s || !s->physics || s->fixed)
      return false;
    s->velocity = {velocity.x, velocity.y};
    return true;
  };
  host.applyForce = [&](Domain domain, const std::string &name, glm::vec3 force,
                        float dt) {
    if (domain == Domain::ThreeD) {
      if (auto *o = FindLogicObject(objects, name)) {
        if (!o->components.physics || o->body.isKinematic)
          return false;
        o->body.force += force;
        return true;
      }
      for (auto &o : studio.objects)
        if (o.name == name) {
          if (!o.physics.enabled || o.physics.isKinematic)
            return false;
          o.physics.force += force;
          return true;
        }
      return false;
    }
    auto *s = FindLogicSprite(studio, name);
    if (!s || !s->physics || s->fixed)
      return false;
    s->velocity +=
        glm::vec2(force.x, force.y) * (dt / std::max(0.01f, s->mass));
    return true;
  };
  host.jump = [&](Domain domain, const std::string &name, float strength) {
    strength = std::max(0.0f, strength);
    if (domain == Domain::ThreeD) {
      if (auto *o = FindLogicObject(objects, name)) {
        if (!o->components.physics || o->body.isKinematic || !o->body.grounded)
          return false;
        o->body.velocity.y = strength;
        o->body.grounded = false;
        return true;
      }
      for (auto &o : studio.objects)
        if (o.name == name) {
          if (!o.physics.enabled || o.physics.isKinematic ||
              !o.physics.grounded)
            return false;
          o.physics.velocity.y = strength;
          o.physics.grounded = false;
          return true;
        }
      return false;
    }
    auto *sprite = FindLogicSprite(studio, name);
    if (!sprite || !sprite->physics || sprite->fixed ||
        !Engine2D::IsGrounded(studio, name))
      return false;
    sprite->velocity.y = -strength;
    return true;
  };
  host.setGravity = [&](Domain domain, const std::string &name, bool enabled) {
    if (domain == Domain::ThreeD) {
      if (auto *o = FindLogicObject(objects, name)) {
        if (!o->components.physics)
          return false;
        o->body.useGravity = enabled;
        return true;
      }
      for (auto &o : studio.objects)
        if (o.name == name) {
          if (!o.physics.enabled)
            return false;
          o.physics.useGravity = enabled;
          return true;
        }
      return false;
    }
    auto *sprite = FindLogicSprite(studio, name);
    if (!sprite)
      return false;
    sprite->gravityScale = enabled ? 1.0f : 0.0f;
    sprite->gravityEnabled = enabled;
    return true;
  };
  host.setVisible = [&](Domain domain, const std::string &name, bool visible) {
    if (domain == Domain::ThreeD) {
      if (auto *o = FindLogicObject(objects, name)) {
        o->visible = visible;
        return true;
      }
      for (auto &o : studio.objects)
        if (o.name == name) {
          o.visible = visible;
          return true;
        }
      return false;
    }
    auto *sprite = FindLogicSprite(studio, name);
    if (!sprite)
      return false;
    sprite->visible = visible;
    return true;
  };
  host.dash = [&](Domain domain, const std::string &name, float speed) {
    if (domain == Domain::ThreeD) {
      if (auto *o = FindLogicObject(objects, name)) {
        if (!o->components.physics || o->body.isKinematic)
          return false;
        const float yaw = glm::radians(o->transform.rotation.y),
                    pitch = glm::radians(o->transform.rotation.x);
        glm::vec3 dir(-std::sin(yaw) * std::cos(pitch), -std::sin(pitch),
                      -std::cos(yaw) * std::cos(pitch));
        o->body.velocity = glm::normalize(dir) * speed;
        return true;
      }
      for (auto &o : studio.objects)
        if (o.name == name) {
          if (!o.physics.enabled || o.physics.isKinematic)
            return false;
          const float yaw = glm::radians(o.rotation.y),
                      pitch = glm::radians(o.rotation.x);
          glm::vec3 dir(-std::sin(yaw) * std::cos(pitch), -std::sin(pitch),
                        -std::cos(yaw) * std::cos(pitch));
          o.physics.velocity = glm::normalize(dir) * speed;
          return true;
        }
      return false;
    }
    auto *sprite = FindLogicSprite(studio, name);
    if (!sprite || !sprite->physics || sprite->fixed)
      return false;
    const glm::vec2 dir(std::cos(sprite->angle), std::sin(sprite->angle));
    sprite->velocity = dir * speed;
    return true;
  };
  host.shoot = [&](Domain domain, const std::string &shooterName,
                   const std::string &projectileType, float speed,
                   bool useGravity) {
    if (domain == Domain::ThreeD) {
      auto *shooter = FindLogicObject(objects, shooterName);
      if (!shooter)
        return false;
      const float yaw = glm::radians(shooter->transform.rotation.y),
                  pitch = glm::radians(shooter->transform.rotation.x);
      const glm::vec3 dir = glm::normalize(
          glm::vec3(-std::sin(yaw) * std::cos(pitch), -std::sin(pitch),
                    -std::cos(yaw) * std::cos(pitch)));
      SceneObject projectile;
      projectile.name = MakeUniqueObjectName(objects, "Projectile");
      projectile.primitive = projectileType == "Cube" ? PrimitiveType::Cube
                             : projectileType == "Cylinder"
                                 ? PrimitiveType::Cylinder
                             : projectileType == "Cone" ? PrimitiveType::Cone
                                                        : PrimitiveType::Sphere;
      projectile.transform.position = shooter->transform.position + dir * 1.6f;
      projectile.transform.scale = glm::vec3(0.22f);
      projectile.color = glm::vec3(1.0f, 0.28f, 0.08f);
      projectile.components.physics = true;
      projectile.body.autoWeight = false;
      projectile.body.mass = 0.15f;
      projectile.body.useGravity = useGravity;
      projectile.body.gravityScale = 1.0f;
      projectile.body.linearDamping = 0.0f;
      projectile.body.velocity = dir * speed;
      RefreshAutoPhysics(projectile);
      objects.push_back(std::move(projectile));
      return true;
    }
    auto *shooter = FindLogicSprite(studio, shooterName);
    if (!shooter)
      return false;
    const glm::vec2 dir(std::cos(shooter->angle), std::sin(shooter->angle));
    Sprite projectile;
    projectile.name = "Projectile";
    int suffix = 2;
    auto used = [&](const std::string &n) {
      for (const auto &x : studio.sprites)
        if (x.name == n)
          return true;
      return false;
    };
    while (used(projectile.name))
      projectile.name = "Projectile " + std::to_string(suffix++);
    projectile.shape = projectileType == "Rectangle" ? SpriteShape::Rectangle
                                                     : SpriteShape::Circle;
    projectile.size = glm::vec2(18.0f);
    projectile.position = shooter->position + dir * 24.0f;
    projectile.angle = shooter->angle;
    projectile.physics = true;
    projectile.gravityScale = useGravity ? 1.0f : 0.0f;
    projectile.velocity = dir * speed;
    projectile.color = ImVec4(1.0f, 0.28f, 0.08f, 1.0f);
    studio.sprites.push_back(std::move(projectile));
    return true;
  };
  host.raycast = [&](Domain domain, const std::string &shooterName,
                     const std::string &targetName, float maxDistance,
                     bool &hit) {
    hit = false;
    maxDistance = std::max(0.0f, maxDistance);
    if (domain == Domain::ThreeD) {
      const auto *shooter = FindLogicObject(objects, shooterName);
      const auto *target = FindLogicObject(objects, targetName);
      if (!shooter || !target || shooter == target)
        return false;
      const float yaw = glm::radians(shooter->transform.rotation.y),
                  pitch = glm::radians(shooter->transform.rotation.x);
      const glm::vec3 dir = glm::normalize(
          glm::vec3(-std::sin(yaw) * std::cos(pitch), -std::sin(pitch),
                    -std::cos(yaw) * std::cos(pitch)));
      float nearest = maxDistance + 1.0f;
      std::string nearestName;
      for (const auto &object : objects) {
        if (object.isCamera || object.primitive == PrimitiveType::Terrain ||
            &object == shooter)
          continue;
        const glm::vec3 delta =
            object.transform.position - shooter->transform.position;
        const float t = glm::dot(delta, dir);
        if (t < 0.0f || t > maxDistance)
          continue;
        const float radius = std::max(
            0.1f, glm::length(glm::abs(object.transform.scale)) * 1.05f);
        const glm::vec3 closest = shooter->transform.position + dir * t;
        if (glm::length(object.transform.position - closest) <= radius &&
            t < nearest) {
          nearest = t;
          nearestName = object.name;
        }
      }
      hit = nearestName == targetName;
      return true;
    }
    const auto *shooter = FindLogicSprite(studio, shooterName);
    const auto *target = FindLogicSprite(studio, targetName);
    if (!shooter || !target || shooter == target)
      return false;
    const glm::vec2 dir(std::cos(shooter->angle), std::sin(shooter->angle));
    float nearest = maxDistance + 1.0f;
    std::string nearestName;
    for (const auto &sprite : studio.sprites) {
      if (&sprite == shooter || !sprite.visible || !sprite.vertexHitbox)
        continue;
      const glm::vec2 delta = sprite.position - shooter->position;
      const float t = glm::dot(delta, dir);
      if (t < 0.0f || t > maxDistance)
        continue;
      const float radius = std::max(sprite.size.x, sprite.size.y) * 0.5f;
      const glm::vec2 closest = shooter->position + dir * t;
      if (glm::length(sprite.position - closest) <= radius && t < nearest) {
        nearest = t;
        nearestName = sprite.name;
      }
    }
    hit = nearestName == targetName;
    return true;
  };
  host.isTouching = [&](Domain domain, const std::string &a,
                        const std::string &b, bool &hit) {
    hit = false;
    if (domain == Domain::TwoD) {
      hit = Engine2D::IsTouching(studio, a, b);
      return FindLogicSprite(studio, a) && FindLogicSprite(studio, b);
    }
    const SceneObject *first = FindLogicObject(objects, a);
    const SceneObject *second = FindLogicObject(objects, b);
    if (first && second && !first->isCamera && !second->isCamera &&
        first->primitive != PrimitiveType::Terrain &&
        second->primitive != PrimitiveType::Terrain) {
      std::vector<glm::vec3> simplex;
      hit = ConvexGJK(*first, *second, first->transform.Matrix(),
                      second->transform.Matrix(), simplex);
      return true;
    }
    const Object3D *firstStudio = nullptr;
    const Object3D *secondStudio = nullptr;
    for (const auto &object : studio.objects) {
      if (object.name == a)
        firstStudio = &object;
      if (object.name == b)
        secondStudio = &object;
    }
    if (!firstStudio || !secondStudio || !firstStudio->colliderEnabled ||
        !secondStudio->colliderEnabled)
      return false;
    const glm::vec3 delta =
        glm::abs(firstStudio->position - secondStudio->position);
    const glm::vec3 half =
        (glm::abs(firstStudio->scale) + glm::abs(secondStudio->scale)) * 0.5f;
    hit = delta.x <= half.x && delta.y <= half.y && delta.z <= half.z;
    return true;
  };
  host.distance = [&](Domain domain, const std::string &a, const std::string &b,
                      float &distance) {
    glm::vec3 pa(0), pb(0);
    if (!host.getPosition(domain, a, pa) || !host.getPosition(domain, b, pb))
      return false;
    distance = glm::length(pa - pb);
    return true;
  };
  host.spawn = [&](Domain domain, const std::string &type,
                   const std::string &requestedName) {
    if (domain == Domain::ThreeD) {
      PrimitiveType primitive = PrimitiveType::Cube;
      if (type == "Sphere")
        primitive = PrimitiveType::Sphere;
      else if (type == "Cylinder")
        primitive = PrimitiveType::Cylinder;
      else if (type == "Cone")
        primitive = PrimitiveType::Cone;
      else if (type == "Plane")
        primitive = PrimitiveType::Plane;
      SpawnObject(objects, selectedObject, camera, primitive);
      if (!requestedName.empty()) {
        const std::string base = requestedName;
        std::string candidate = base;
        int suffix = 2;
        auto usedBeforeLast = [&](const std::string &n) {
          for (size_t i = 0; i + 1 < objects.size(); ++i)
            if (objects[i].name == n)
              return true;
          return false;
        };
        while (usedBeforeLast(candidate))
          candidate = base + " " + std::to_string(suffix++);
        objects.back().name = candidate;
      }
      return true;
    }
    Sprite sprite;
    sprite.shape =
        (type == "Circle") ? SpriteShape::Circle : SpriteShape::Rectangle;
    const std::string base = requestedName.empty() ? type : requestedName;
    sprite.name = base;
    int suffix = 2;
    auto used = [&](const std::string &n) {
      for (const auto &x : studio.sprites)
        if (x.name == n)
          return true;
      return false;
    };
    while (used(sprite.name))
      sprite.name = base + " " + std::to_string(suffix++);
    sprite.position = {0.0f, 0.0f};
    sprite.physics = false;
    studio.sprites.push_back(sprite);
    studio.selected2D = (int)studio.sprites.size() - 1;
    studio.activeMode = 0;
    return true;
  };
  host.destroy = [&](Domain domain, const std::string &name,
                     const std::string &) {
    if (domain == Domain::ThreeD) {
      SceneObject *object = FindLogicObject(objects, name);
      if (!object)
        return false;
      const int i = static_cast<int>(object - objects.data());
      objects.erase(objects.begin() + i);
      if (selectedObject == i)
        selectedObject = -1;
      else if (selectedObject > i)
        --selectedObject;
      for (int j = 0; j < (int)objects.size(); ++j)
        objects[j].selected = (j == selectedObject);
      return true;
    }
    Sprite *sprite = FindLogicSprite(studio, name);
    if (!sprite)
      return false;
    const int i = static_cast<int>(sprite - studio.sprites.data());
    studio.sprites.erase(studio.sprites.begin() + i);
    if (studio.selected2D == i)
      studio.selected2D = -1;
    else if (studio.selected2D > i)
      --studio.selected2D;
    return true;
  };
  host.keyHeld = [](const std::string &key) {
    std::string name = key;
    for (char &c : name)
      c = (char)std::toupper((unsigned char)c);
    if (name == "SPACE")
      name = "Space";
    else if (name == "UP")
      name = "Up";
    else if (name == "DOWN")
      name = "Down";
    else if (name == "LEFT")
      name = "Left";
    else if (name == "RIGHT")
      name = "Right";
    else if (name == "SHIFT")
      name = "Left Shift";
    else if (name == "CTRL")
      name = "Left Ctrl";
    else if (name == "ALT")
      name = "Left Alt";
    SDL_Scancode code = SDL_GetScancodeFromName(name.c_str());
    if (code == SDL_SCANCODE_UNKNOWN)
      return false;
    const bool *state = SDL_GetKeyboardState(nullptr);
    return state && state[code];
  };
  host.playTone = [](float frequency, float duration) {
    gAudio.PlayTone(std::clamp(frequency, 40.0f, 2000.0f),
                    std::clamp(duration, 0.01f, 2.0f), 0.07f);
  };
  host.log = [&](const std::string &message) { studio.Log(message); };
  host.listObjects = [&](Domain domain) {
    std::vector<std::string> names;
    if (domain == Domain::ThreeD) {
      for (const auto &o : objects)
        if (!o.isCamera && o.primitive != PrimitiveType::Terrain)
          names.push_back(o.name);
      for (const auto &o : studio.objects)
        names.push_back(o.name);
    } else
      for (const auto &s : studio.sprites)
        names.push_back(s.name);
    return names;
  };
  return host;
}

static const char *LogicConditionName(MyLogic::ConditionKind k) {
  switch (k) {
  case MyLogic::ConditionKind::Always:
    return "Always";
  case MyLogic::ConditionKind::KeyHeld:
    return "Key is held";
  case MyLogic::ConditionKind::Collision:
    return "Objects collide";
  case MyLogic::ConditionKind::DistanceLess:
    return "Distance is less than";
  case MyLogic::ConditionKind::Every:
    return "Every N seconds";
  case MyLogic::ConditionKind::Delay:
    return "Wait delay";
  case MyLogic::ConditionKind::Raycast:
    return "Raycast hits target";
  case MyLogic::ConditionKind::TimedWindow:
    return "Timed window (true temporarily)";
  }
  return "Unknown";
}
static const char *LogicActionName(MyLogic::ActionKind k) {
  switch (k) {
  case MyLogic::ActionKind::Move:
    return "Move";
  case MyLogic::ActionKind::MoveTo:
    return "Move To";
  case MyLogic::ActionKind::MoveForward:
    return "Move Forward";
  case MyLogic::ActionKind::LookAt:
    return "Look At";
  case MyLogic::ActionKind::Rotate:
    return "Rotate";
  case MyLogic::ActionKind::FollowObject:
    return "Follow Object";
  case MyLogic::ActionKind::ApplyForce:
    return "Apply Force";
  case MyLogic::ActionKind::SetVelocity:
    return "Set Velocity";
  case MyLogic::ActionKind::SetPosition:
    return "Set Position";
  case MyLogic::ActionKind::SetRotation:
    return "Set Rotation";
  case MyLogic::ActionKind::SetScale:
    return "Set Scale / Size";
  case MyLogic::ActionKind::SpawnObject:
    return "Spawn Object";
  case MyLogic::ActionKind::DestroyObject:
    return "Destroy Object";
  case MyLogic::ActionKind::PlayTone:
    return "Play Tone";
  case MyLogic::ActionKind::SetVariable:
    return "Set Variable";
  case MyLogic::ActionKind::AddVariable:
    return "Add Variable";
  case MyLogic::ActionKind::Custom:
    return "Custom Function";
  case MyLogic::ActionKind::Jump:
    return "Jump";
  case MyLogic::ActionKind::SetGravity:
    return "Set Gravity";
  case MyLogic::ActionKind::Shoot:
    return "Shoot Projectile";
  case MyLogic::ActionKind::Dash:
    return "Dash";
  case MyLogic::ActionKind::Teleport:
    return "Teleport";
  case MyLogic::ActionKind::Stop:
    return "Stop Movement";
  case MyLogic::ActionKind::SetVisible:
    return "Set Visible";
  case MyLogic::ActionKind::LegacyDisabled:
    return "Unsupported (legacy)";
  }
  return "Unknown";
}
static void LogicObjectPicker(const char *label, std::string &selected,
                              const std::vector<std::string> &names) {
  if (ImGui::BeginCombo(label, selected.empty() ? "Select object"
                                                : selected.c_str())) {
    for (const auto &name : names)
      if (ImGui::Selectable(name.c_str(), selected == name))
        selected = name;
    ImGui::EndCombo();
  }
}
static void DrawLogicEventDetails(MyLogic::Event &event,
                                  const std::vector<std::string> &names,
                                  const std::string &ownerName, int depth = 0) {
  ImGui::PushID(&event);

  char eventName[128]{};
  std::snprintf(eventName, sizeof(eventName), "%s", event.name.c_str());
  if (ImGui::InputText("Event name", eventName, sizeof(eventName)))
    event.name = eventName;

  ImGui::Checkbox("Enabled", &event.enabled);
  ImGui::SameLine();
  ImGui::Checkbox("Run once", &event.once);
  ImGui::SameLine();
  const char *logicModes[] = {"AND (all conditions)", "OR (any condition)"};
  int logicMode = event.useAnd ? 0 : 1;
  ImGui::SetNextItemWidth(190.0f);
  if (ImGui::Combo("Condition rule", &logicMode, logicModes, 2))
    event.useAnd = logicMode == 0;

  // CONDITIONS
  if (ImGui::CollapsingHeader("Conditions (IF)",
                              ImGuiTreeNodeFlags_DefaultOpen)) {
    for (size_t i = 0; i < event.conditions.size(); ++i) {
      ImGui::PushID(static_cast<int>(i));
      auto &c = event.conditions[i];

      const char *conditionNames[] = {"Always",
                                      "Key is held",
                                      "On collision",
                                      "Distance is less than",
                                      "Every N seconds",
                                      "Wait delay",
                                      "Raycast hits target",
                                      "Timed window (true temporarily)"};
      int kind = static_cast<int>(c.kind);
      ImGui::SetNextItemWidth(210.0f);
      if (ImGui::Combo("Condition", &kind, conditionNames,
                       IM_ARRAYSIZE(conditionNames))) {
        c.kind = static_cast<MyLogic::ConditionKind>(kind);
        if (c.kind == MyLogic::ConditionKind::Collision && c.objectA.empty())
          c.objectA = ownerName;
        if (c.kind == MyLogic::ConditionKind::KeyHeld && c.key.empty())
          c.key = "SPACE";
        if (c.kind == MyLogic::ConditionKind::DistanceLess && c.value <= 0.0f)
          c.value = 5.0f;
        if ((c.kind == MyLogic::ConditionKind::Every ||
             c.kind == MyLogic::ConditionKind::Delay ||
             c.kind == MyLogic::ConditionKind::TimedWindow) &&
            c.value <= 0.0f)
          c.value = 1.0f;
        if (c.kind == MyLogic::ConditionKind::TimedWindow && c.duration <= 0.0f)
          c.duration = 3.0f;
      }

      if (c.kind == MyLogic::ConditionKind::KeyHeld) {
        char key[48]{};
        std::snprintf(key, sizeof(key), "%s", c.key.c_str());
        ImGui::SetNextItemWidth(130.0f);
        if (ImGui::InputText("Key", key, sizeof(key)))
          c.key = key;
      } else if (c.kind == MyLogic::ConditionKind::Collision ||
                 c.kind == MyLogic::ConditionKind::DistanceLess ||
                 c.kind == MyLogic::ConditionKind::Raycast) {
        if (c.objectA.empty())
          c.objectA = ownerName;
        LogicObjectPicker("Object A", c.objectA, names);
        LogicObjectPicker(c.kind == MyLogic::ConditionKind::Collision
                              ? "Collides with"
                              : (c.kind == MyLogic::ConditionKind::Raycast
                                     ? "Raycast target"
                                     : "Object B"),
                          c.objectB, names);
      }

      if (c.kind == MyLogic::ConditionKind::DistanceLess ||
          c.kind == MyLogic::ConditionKind::Raycast) {
        ImGui::DragFloat(c.kind == MyLogic::ConditionKind::Raycast
                             ? "Maximum ray distance"
                             : "Distance threshold",
                         &c.value, 0.1f, 0.0f, 10000.0f);
      } else if (c.kind == MyLogic::ConditionKind::Every ||
                 c.kind == MyLogic::ConditionKind::Delay) {
        ImGui::DragFloat(c.kind == MyLogic::ConditionKind::Every
                             ? "Repeat every (seconds)"
                             : "Wait (seconds)",
                         &c.value, 0.05f, 0.0f, 3600.0f);
      } else if (c.kind == MyLogic::ConditionKind::TimedWindow) {
        ImGui::DragFloat("Start after (seconds)", &c.value, 0.05f, 0.0f,
                         3600.0f);
        ImGui::DragFloat("Remain true for (seconds)", &c.duration, 0.05f, 0.01f,
                         3600.0f);
        ImGui::TextDisabled(
            "The timer advances while this condition is evaluated. In an AND "
            "rule, place it after the trigger condition.");
      }

      if (ImGui::SmallButton("Remove condition")) {
        event.conditions.erase(event.conditions.begin() + static_cast<long>(i));
        ImGui::PopID();
        break;
      }
      ImGui::Separator();
      ImGui::PopID();
    }

    if (ImGui::Button("+ Add condition")) {
      MyLogic::Condition c;
      c.kind = MyLogic::ConditionKind::Collision;
      c.objectA = ownerName;
      event.conditions.push_back(c);
    }
  }

  // ACTIONS
  if (ImGui::CollapsingHeader("Actions (THEN)",
                              ImGuiTreeNodeFlags_DefaultOpen)) {
    struct ActionChoice {
      const char *label;
      MyLogic::ActionKind kind;
    };
    static const ActionChoice movement[] = {
        {"Move", MyLogic::ActionKind::Move},
        {"Move To", MyLogic::ActionKind::MoveTo},
        {"Move Forward", MyLogic::ActionKind::MoveForward},
        {"Stop", MyLogic::ActionKind::Stop}};
    static const ActionChoice rotation[] = {
        {"Rotate", MyLogic::ActionKind::Rotate},
        {"Look At", MyLogic::ActionKind::LookAt}};
    static const ActionChoice physics[] = {
        {"Apply Force", MyLogic::ActionKind::ApplyForce},
        {"Set Velocity", MyLogic::ActionKind::SetVelocity},
        {"Set Gravity", MyLogic::ActionKind::SetGravity},
        {"Jump", MyLogic::ActionKind::Jump}};
    static const ActionChoice character[] = {
        {"Dash", MyLogic::ActionKind::Dash},
        {"Teleport", MyLogic::ActionKind::Teleport},
        {"Follow Object", MyLogic::ActionKind::FollowObject}};
    static const ActionChoice combat[] = {
        {"Shoot Projectile", MyLogic::ActionKind::Shoot}};
    static const ActionChoice objectControl[] = {
        {"Set Position", MyLogic::ActionKind::SetPosition},
        {"Set Rotation", MyLogic::ActionKind::SetRotation},
        {"Set Scale", MyLogic::ActionKind::SetScale},
        {"Set Visibility", MyLogic::ActionKind::SetVisible},
        {"Spawn Object", MyLogic::ActionKind::SpawnObject},
        {"Destroy Object", MyLogic::ActionKind::DestroyObject}};
    static const ActionChoice variables[] = {
        {"Set Variable", MyLogic::ActionKind::SetVariable},
        {"Add Variable", MyLogic::ActionKind::AddVariable}};
    static const ActionChoice audio[] = {
        {"Play Tone", MyLogic::ActionKind::PlayTone}};
    static const ActionChoice custom[] = {
        {"Custom Function", MyLogic::ActionKind::Custom}};

    auto drawChoices = [&](const char *category, const ActionChoice *choices,
                           int count, MyLogic::Action &action,
                           int actionIndex) {
      ImGui::TextDisabled("%s", category);
      for (int n = 0; n < count; ++n) {
        ImGui::PushID(actionIndex * 100 + n);
        if (ImGui::Selectable(choices[n].label,
                              action.kind == choices[n].kind)) {
          action.kind = choices[n].kind;
          action.target = ownerName;
          if (action.kind == MyLogic::ActionKind::Jump)
            action.value = 8.0f;
          if (action.kind == MyLogic::ActionKind::Dash)
            action.value = 15.0f;
          if (action.kind == MyLogic::ActionKind::MoveForward)
            action.value = 5.0f;
          if (action.kind == MyLogic::ActionKind::Shoot) {
            action.other = "Sphere";
            action.value = 25.0f;
            action.vector.x = 1.0f;
          }
          if (action.kind == MyLogic::ActionKind::SetGravity ||
              action.kind == MyLogic::ActionKind::SetVisible)
            action.value = 1.0f;
        }
        ImGui::PopID();
      }
    };

    if (ImGui::TreeNode("Action Combos")) {
      ImGui::TextWrapped(
          "Add a coordinated group of actions to this behaviour. They run "
          "together when its conditions pass.");
      auto addAction = [&](MyLogic::ActionKind kind, const std::string &target,
                           const std::string &other, const std::string &text,
                           glm::vec3 vector, float value) {
        MyLogic::Action a;
        a.kind = kind;
        a.target = target;
        a.other = other;
        a.text = text;
        a.vector = vector;
        a.value = value;
        event.actions.push_back(std::move(a));
      };
      if (ImGui::Button("Chase + Look At")) {
        addAction(MyLogic::ActionKind::FollowObject, ownerName, "Target", {},
                  glm::vec3(0), 3.0f);
        addAction(MyLogic::ActionKind::LookAt, ownerName, "Target", {},
                  glm::vec3(0), 0.0f);
      }
      ImGui::SameLine();
      if (ImGui::Button("Jump + Dash")) {
        const bool twoD = event.domain == MyLogic::Domain::TwoD;
        addAction(MyLogic::ActionKind::Jump, ownerName, {}, {}, glm::vec3(0),
                  twoD ? 480.0f : 8.0f);
        addAction(MyLogic::ActionKind::Dash, ownerName, {}, {}, glm::vec3(0),
                  twoD ? 900.0f : 15.0f);
      }
      if (ImGui::Button("Move + Rotate")) {
        addAction(MyLogic::ActionKind::MoveForward, ownerName, {}, {},
                  glm::vec3(0),
                  event.domain == MyLogic::Domain::TwoD ? 180.0f : 4.0f);
        addAction(MyLogic::ActionKind::Rotate, ownerName, {}, {},
                  glm::vec3(0, 0, 90.0f), 45.0f);
      }
      ImGui::SameLine();
      if (ImGui::Button("Shoot + Sound")) {
        addAction(MyLogic::ActionKind::Shoot, ownerName,
                  event.domain == MyLogic::Domain::TwoD ? "Circle" : "Sphere",
                  {}, glm::vec3(1, 0, 0),
                  event.domain == MyLogic::Domain::TwoD ? 450.0f : 25.0f);
        addAction(MyLogic::ActionKind::PlayTone, {}, {}, {},
                  glm::vec3(0.12f, 0, 0), 660.0f);
      }
      if (ImGui::Button("Teleport + Sound")) {
        addAction(MyLogic::ActionKind::Teleport, ownerName, {}, {},
                  event.domain == MyLogic::Domain::TwoD ? glm::vec3(0, 100, 0)
                                                        : glm::vec3(0, 2, 0),
                  0.0f);
        addAction(MyLogic::ActionKind::PlayTone, {}, {}, {},
                  glm::vec3(0.16f, 0, 0), 440.0f);
      }
      ImGui::SameLine();
      if (ImGui::Button("Stop + Hide")) {
        addAction(MyLogic::ActionKind::Stop, ownerName, {}, {}, glm::vec3(0),
                  0.0f);
        addAction(MyLogic::ActionKind::SetVisible, ownerName, {}, {},
                  glm::vec3(0), 0.0f);
      }
      ImGui::SameLine();
      if (ImGui::Button("Spawn + Sound")) {
        addAction(MyLogic::ActionKind::SpawnObject, ownerName,
                  event.domain == MyLogic::Domain::TwoD ? "Circle" : "Sphere",
                  {},
                  event.domain == MyLogic::Domain::TwoD ? glm::vec3(24, 0, 0)
                                                        : glm::vec3(0, 1, 0),
                  0.0f);
        addAction(MyLogic::ActionKind::PlayTone, {}, {}, {},
                  glm::vec3(0.14f, 0, 0), 520.0f);
      }
      if (ImGui::Button("Follow + Shoot")) {
        addAction(MyLogic::ActionKind::FollowObject, ownerName, "Target", {},
                  glm::vec3(0),
                  event.domain == MyLogic::Domain::TwoD ? 180.0f : 3.0f);
        addAction(MyLogic::ActionKind::Shoot, ownerName,
                  event.domain == MyLogic::Domain::TwoD ? "Circle" : "Sphere",
                  {}, glm::vec3(1, 0, 0),
                  event.domain == MyLogic::Domain::TwoD ? 450.0f : 25.0f);
      }
      ImGui::SameLine();
      if (ImGui::Button("Platformer Burst")) {
        addAction(MyLogic::ActionKind::Jump, ownerName, {}, {}, glm::vec3(0),
                  event.domain == MyLogic::Domain::TwoD ? 520.0f : 8.0f);
        addAction(MyLogic::ActionKind::Dash, ownerName, {}, {}, glm::vec3(0),
                  event.domain == MyLogic::Domain::TwoD ? 1000.0f : 15.0f);
        addAction(MyLogic::ActionKind::PlayTone, {}, {}, {},
                  glm::vec3(0.10f, 0, 0), 740.0f);
      }
      ImGui::TreePop();
    }

    for (size_t i = 0; i < event.actions.size(); ++i) {
      ImGui::PushID(1000 + static_cast<int>(i));
      auto &a = event.actions[i];

      const char *currentAction = LogicActionName(a.kind);
      if (ImGui::BeginCombo("Action", currentAction)) {
        drawChoices("MOVEMENT", movement, IM_ARRAYSIZE(movement), a,
                    static_cast<int>(i));
        ImGui::Separator();
        drawChoices("ROTATION", rotation, IM_ARRAYSIZE(rotation), a,
                    static_cast<int>(i));
        ImGui::Separator();
        drawChoices("PHYSICS", physics, IM_ARRAYSIZE(physics), a,
                    static_cast<int>(i));
        ImGui::Separator();
        drawChoices("CHARACTER", character, IM_ARRAYSIZE(character), a,
                    static_cast<int>(i));
        ImGui::Separator();
        drawChoices("COMBAT", combat, IM_ARRAYSIZE(combat), a,
                    static_cast<int>(i));
        ImGui::Separator();
        drawChoices("OBJECT CONTROL", objectControl,
                    IM_ARRAYSIZE(objectControl), a, static_cast<int>(i));
        ImGui::Separator();
        drawChoices("VARIABLES", variables, IM_ARRAYSIZE(variables), a,
                    static_cast<int>(i));
        ImGui::Separator();
        drawChoices("AUDIO", audio, IM_ARRAYSIZE(audio), a,
                    static_cast<int>(i));
        ImGui::Separator();
        drawChoices("CUSTOM", custom, IM_ARRAYSIZE(custom), a,
                    static_cast<int>(i));
        ImGui::EndCombo();
      }

      if (a.kind == MyLogic::ActionKind::Custom) {
        char value[96]{};
        std::snprintf(value, sizeof(value), "%s", a.text.c_str());
        if (ImGui::InputText("Registered function", value, sizeof(value)))
          a.text = value;
      } else if (a.kind == MyLogic::ActionKind::SpawnObject) {
        char type[64]{};
        std::snprintf(type, sizeof(type), "%s", a.text.c_str());
        if (ImGui::InputText("Object type", type, sizeof(type)))
          a.text = type;
        char objectName[96]{};
        std::snprintf(objectName, sizeof(objectName), "%s", a.target.c_str());
        if (ImGui::InputText("Spawned object name", objectName,
                             sizeof(objectName)))
          a.target = objectName;
      } else if (a.kind == MyLogic::ActionKind::PlayTone) {
        ImGui::DragFloat("Frequency (Hz)", &a.value, 5.0f, 40.0f, 2000.0f);
        ImGui::DragFloat("Duration (seconds)", &a.vector.x, 0.01f, 0.01f, 2.0f);
      } else if (a.kind == MyLogic::ActionKind::Shoot) {
        LogicObjectPicker("Shooter", a.target, names);
        char type[48]{};
        std::snprintf(type, sizeof(type), "%s", a.other.c_str());
        if (ImGui::InputText("Projectile type", type, sizeof(type)))
          a.other = type;
        ImGui::DragFloat("Projectile speed", &a.value, 0.5f, 0.0f, 500.0f);
        bool gravity = a.vector.x > 0.5f;
        if (ImGui::Checkbox("Projectile gravity", &gravity))
          a.vector.x = gravity ? 1.0f : 0.0f;
      } else if (a.kind == MyLogic::ActionKind::SetVariable ||
                 a.kind == MyLogic::ActionKind::AddVariable) {
        char variable[96]{};
        std::snprintf(variable, sizeof(variable), "%s", a.target.c_str());
        if (ImGui::InputText("Variable name", variable, sizeof(variable)))
          a.target = variable;
        ImGui::DragFloat("Value", &a.value, 0.1f);
      } else {
        LogicObjectPicker("Target object", a.target, names);
        if (a.kind == MyLogic::ActionKind::LookAt ||
            a.kind == MyLogic::ActionKind::FollowObject)
          LogicObjectPicker("Other object", a.other, names);

        if (a.kind == MyLogic::ActionKind::Jump)
          ImGui::DragFloat("Jump strength", &a.value, 0.2f, 0.0f, 100.0f);
        else if (a.kind == MyLogic::ActionKind::Dash)
          ImGui::DragFloat("Dash speed", &a.value, 0.5f, 0.0f, 500.0f);
        else if (a.kind == MyLogic::ActionKind::MoveForward ||
                 a.kind == MyLogic::ActionKind::FollowObject)
          ImGui::DragFloat("Speed", &a.value, 0.1f, -1000.0f, 1000.0f);
        else if (a.kind == MyLogic::ActionKind::SetGravity ||
                 a.kind == MyLogic::ActionKind::SetVisible) {
          bool enabled = a.value > 0.5f;
          if (ImGui::Checkbox(a.kind == MyLogic::ActionKind::SetGravity
                                  ? "Gravity enabled"
                                  : "Visible",
                              &enabled))
            a.value = enabled ? 1.0f : 0.0f;
        } else if (a.kind == MyLogic::ActionKind::Move ||
                   a.kind == MyLogic::ActionKind::MoveTo ||
                   a.kind == MyLogic::ActionKind::SetPosition ||
                   a.kind == MyLogic::ActionKind::Teleport ||
                   a.kind == MyLogic::ActionKind::Rotate ||
                   a.kind == MyLogic::ActionKind::SetRotation ||
                   a.kind == MyLogic::ActionKind::SetScale ||
                   a.kind == MyLogic::ActionKind::ApplyForce ||
                   a.kind == MyLogic::ActionKind::SetVelocity) {
          ImGui::DragFloat3("X / Y / Z", &a.vector.x, 0.1f);
        }
      }

      if (ImGui::SmallButton("Remove action")) {
        event.actions.erase(event.actions.begin() + static_cast<long>(i));
        ImGui::PopID();
        break;
      }
      ImGui::Separator();
      ImGui::PopID();
    }

    if (ImGui::Button("+ Add action")) {
      MyLogic::Action action;
      action.kind = MyLogic::ActionKind::MoveForward;
      action.target = ownerName;
      action.value = 5.0f;
      event.actions.push_back(action);
    }
  }

  if (depth < 3 && ImGui::CollapsingHeader("Sub-events")) {
    if (ImGui::Button("+ Add sub-event")) {
      MyLogic::Event child;
      child.name = "Sub-event";
      child.domain = event.domain;
      child.conditions.push_back(MyLogic::Condition{});
      event.subEvents.push_back(std::move(child));
    }
    for (size_t i = 0; i < event.subEvents.size(); ++i) {
      ImGui::PushID(2000 + static_cast<int>(i));
      if (ImGui::TreeNode(event.subEvents[i].name.c_str())) {
        DrawLogicEventDetails(event.subEvents[i], names, ownerName, depth + 1);
        ImGui::TreePop();
      }
      ImGui::PopID();
    }
  }

  ImGui::PopID();
}

static void DrawLogicEditor(MyLogic::Runtime &logic, Studio &studio,
                            std::vector<SceneObject> &objects,
                            int &selectedObject) {
  static int selectedEvent = 0;
  static int scriptDomain = 0;
  static char search[96]{};
  static char scriptBuffer[8192]{};
  static bool scriptInitialized = false;
  static std::string lastScript;
  if (!scriptInitialized || lastScript != logic.ScriptSource()) {
    std::snprintf(scriptBuffer, sizeof(scriptBuffer), "%s",
                  logic.ScriptSource().c_str());
    lastScript = logic.ScriptSource();
    scriptDomain = logic.ScriptDomain() == MyLogic::Domain::TwoD ? 1 : 0;
    scriptInitialized = true;
  }
  if (!ImGui::Begin("Logic Editor")) {
    ImGui::End();
    return;
  }
  ImGui::TextDisabled(
      "Create behaviour rules by choosing conditions and actions.");
  const std::string path =
      (fs::path(studio.assetFolder) / "behaviours.mylogic").string();
  if (ImGui::Button("Save Behaviours")) {
    std::string defaultObject = "";
    if (scriptDomain == 0) {
      if (selectedObject >= 0 && selectedObject < (int)objects.size())
        defaultObject = objects[selectedObject].name;
    } else if (studio.selected2D >= 0 &&
               studio.selected2D < (int)studio.sprites.size())
      defaultObject = studio.sprites[studio.selected2D].name;
    const bool scriptOK = logic.CompileScript(
        scriptBuffer, defaultObject,
        scriptDomain ? MyLogic::Domain::TwoD : MyLogic::Domain::ThreeD);
    if (!scriptOK) {
      for (const auto &e : logic.Errors())
        studio.Log(
            "Behaviours were NOT saved because the script has an error: " + e);
      return;
    }
    std::string error;
    if (logic.Save(path, error))
      studio.Log("Saved behaviours and compiled code: " + path);
    else
      studio.Log(error);
  }
  ImGui::SameLine();
  if (ImGui::Button("Load Behaviours")) {
    std::string error;
    std::string selected =
        selectedObject >= 0 && selectedObject < (int)objects.size()
            ? objects[selectedObject].name
            : "Cube";
    if (logic.Load(path, selected, MyLogic::Domain::ThreeD, error)) {
      lastScript.clear();
      scriptInitialized = false;
      scriptDomain = logic.ScriptDomain() == MyLogic::Domain::TwoD ? 1 : 0;
      studio.Log("Loaded logic: " + path);
    } else
      studio.Log(error);
  }
  ImGui::SameLine();
  ImGui::TextDisabled("Saved as Assets/behaviours.mylogic");
  if (ImGui::BeginTabBar("LogicTabs")) {
    if (ImGui::BeginTabItem("Behaviours")) {
      ImGui::BeginChild("LogicEventList", ImVec2(220, 0), true);
      if (ImGui::Button("+ New Event", ImVec2(-1, 0))) {
        MyLogic::Event e;
        e.name = "Event " + std::to_string(logic.visualEvents.size() + 1);
        MyLogic::Condition firstCondition;
        firstCondition.kind = MyLogic::ConditionKind::KeyHeld;
        firstCondition.key = "W";
        e.conditions.push_back(firstCondition);
        if (!objects.empty()) {
          MyLogic::Action a;
          a.kind = MyLogic::ActionKind::MoveForward;
          a.target = objects.front().name;
          a.value = 3.0f;
          e.actions.push_back(a);
        }
        logic.visualEvents.push_back(e);
        selectedEvent = (int)logic.visualEvents.size() - 1;
      }
      for (int i = 0; i < (int)logic.visualEvents.size(); ++i)
        if (ImGui::Selectable(logic.visualEvents[i].name.c_str(),
                              selectedEvent == i))
          selectedEvent = i;
      ImGui::EndChild();
      ImGui::SameLine();
      ImGui::BeginChild("LogicEventInspector", ImVec2(0, 0), true);
      if (selectedEvent >= 0 &&
          selectedEvent < (int)logic.visualEvents.size()) {
        auto &event = logic.visualEvents[selectedEvent];
        if (ImGui::RadioButton("3D Scene",
                               event.domain == MyLogic::Domain::ThreeD))
          event.domain = MyLogic::Domain::ThreeD;
        ImGui::SameLine();
        if (ImGui::RadioButton("2D Canvas",
                               event.domain == MyLogic::Domain::TwoD))
          event.domain = MyLogic::Domain::TwoD;
        std::vector<std::string> names;
        if (event.domain == MyLogic::Domain::ThreeD) {
          for (const auto &o : objects)
            if (!o.isCamera && o.primitive != PrimitiveType::Terrain)
              names.push_back(o.name);
        } else
          for (const auto &s : studio.sprites)
            names.push_back(s.name);
        const std::string ownerName =
            !event.actions.empty() && !event.actions.front().target.empty()
                ? event.actions.front().target
                : (event.domain == MyLogic::Domain::ThreeD &&
                           selectedObject >= 0 &&
                           selectedObject < static_cast<int>(objects.size())
                       ? objects[selectedObject].name
                       : (event.domain == MyLogic::Domain::TwoD &&
                                  studio.selected2D >= 0 &&
                                  studio.selected2D <
                                      static_cast<int>(studio.sprites.size())
                              ? studio.sprites[studio.selected2D].name
                              : std::string{}));
        DrawLogicEventDetails(event, names, ownerName);
        ImGui::Separator();
        if (ImGui::Button("Duplicate")) {
          MyLogic::Event copy = event;
          copy.name += " Copy";
          logic.visualEvents.insert(
              logic.visualEvents.begin() + selectedEvent + 1, copy);
          ++selectedEvent;
        }
        ImGui::SameLine();
        if (ImGui::Button("Move Up") && selectedEvent > 0) {
          std::swap(logic.visualEvents[selectedEvent],
                    logic.visualEvents[selectedEvent - 1]);
          --selectedEvent;
        }
        ImGui::SameLine();
        if (ImGui::Button("Move Down") &&
            selectedEvent + 1 < (int)logic.visualEvents.size()) {
          std::swap(logic.visualEvents[selectedEvent],
                    logic.visualEvents[selectedEvent + 1]);
          ++selectedEvent;
        }
        ImGui::SameLine();
        if (ImGui::Button("Delete")) {
          logic.visualEvents.erase(logic.visualEvents.begin() + selectedEvent);
          selectedEvent =
              std::min(selectedEvent, (int)logic.visualEvents.size() - 1);
        }
      } else
        ImGui::TextDisabled("Create or select an event.");
      ImGui::EndChild();
      ImGui::EndTabItem();
    }
    if (ImGui::BeginTabItem("Behaviour Code")) {
      static bool compiled = true;
      if (ImGui::RadioButton("3D", scriptDomain == 0))
        scriptDomain = 0;
      ImGui::SameLine();
      if (ImGui::RadioButton("2D", scriptDomain == 1))
        scriptDomain = 1;
      ImGui::TextDisabled("Use semicolons between commands. Object names are "
                          "resolved safely at runtime.");
      struct ScriptSuggestion {
        const char *name;
        const char *signature;
        const char *insert;
        const char *description;
      };
      static const ScriptSuggestion scriptSuggestions[] = {
          {"OnKey", "OnKey(\"R\", action)",
           "OnKey(\"R\", Shoot(\"Cube\", \"Sphere\", 25, false));",
           "Run an action while a key is held."},
          {"Every", "Every(seconds, action)",
           "Every(2, SpawnObject(\"Cube\"));",
           "Repeat an action on an interval."},
          {"Wait", "Wait(seconds, action)", "Wait(1, PlayTone(660, 0.1));",
           "Run an action after a delay."},
          {"OnCollision", "OnCollision(other, action)",
           "OnCollision(\"Cube\", PlayTone(660, 0.1));",
           "Run an action when objects collide."},
          {"OnDistance", "OnDistance(a, b, distance, action)",
           "OnDistance(\"Player\", \"Cube\", 5, PlayTone(660, 0.1));",
           "Run an action when two objects are close."},
          {"OnRaycast", "OnRaycast(shooter, target, distance, action)",
           "OnRaycast(\"Player\", \"Cube\", 100, PlayTone(660, 0.1));",
           "Run an action when a ray detects its target."},
          {"Move", "Move(object, x, y, z)", "Move(\"Cube\", 1, 0, 0);",
           "Move an object by an offset."},
          {"MoveTo", "MoveTo(object, x, y, z)", "MoveTo(\"Cube\", 0, 2, 0);",
           "Set an object's position."},
          {"MoveForward", "MoveForward(object, speed)",
           "MoveForward(\"Cube\", 5);",
           "Move along the object's forward direction."},
          {"Rotate", "Rotate(object, x, y, z)", "Rotate(\"Cube\", 0, 90, 0);",
           "Rotate an object."},
          {"LookAt", "LookAt(object, target)", "LookAt(\"Cube\", \"Player\");",
           "Turn an object toward another object."},
          {"FollowObject", "FollowObject(object, target, speed)",
           "FollowObject(\"Cube\", \"Player\", 3);", "Follow another object."},
          {"ApplyForce", "ApplyForce(object, x, y, z)",
           "ApplyForce(\"Cube\", 0, 5, 0);", "Apply a force to an object."},
          {"SetVelocity", "SetVelocity(object, x, y, z)",
           "SetVelocity(\"Cube\", 0, 5, 0);", "Set an object's velocity."},
          {"SetPosition", "SetPosition(object, x, y, z)",
           "SetPosition(\"Cube\", 0, 2, 0);",
           "Set an object's position directly."},
          {"SetRotation", "SetRotation(object, x, y, z)",
           "SetRotation(\"Cube\", 0, 45, 0);", "Set an object's rotation."},
          {"SetScale", "SetScale(object, x, y, z)",
           "SetScale(\"Cube\", 2, 2, 2);", "Set an object's scale."},
          {"Shoot", "Shoot(shooter, type, speed, gravity)",
           "Shoot(\"Cube\", \"Sphere\", 25, false);",
           "Spawn and launch a projectile."},
          {"SpawnObject", "SpawnObject(type)", "SpawnObject(\"Cube\");",
           "Spawn an object."},
          {"DestroyObject", "DestroyObject(object)", "DestroyObject(\"Cube\");",
           "Remove an object."},
          {"Jump", "Jump(object, strength)", "Jump(\"Player\", 8);",
           "Make an object jump."},
          {"Dash", "Dash(object, strength)", "Dash(\"Player\", 15);",
           "Dash an object."},
          {"SetGravity", "SetGravity(object, enabled)",
           "SetGravity(\"Cube\", false);", "Enable or disable gravity."},
          {"Teleport", "Teleport(object, x, y, z)",
           "Teleport(\"Cube\", 0, 5, 0);", "Move an object instantly."},
          {"Stop", "Stop(object)", "Stop(\"Cube\");",
           "Stop an object's movement."},
          {"SetVisible", "SetVisible(object, visible)",
           "SetVisible(\"Cube\", false);", "Show or hide an object."},
          {"PlayTone", "PlayTone(frequency, duration)", "PlayTone(660, 0.1);",
           "Play a generated tone."},
          {"SetVariable", "SetVariable(name, value)",
           "SetVariable(\"score\", 0);", "Set a logic variable."},
          {"AddVariable", "AddVariable(name, amount)",
           "AddVariable(\"score\", 1);", "Add to a logic variable."},
      };
      static char suggestionSearch[96] = {};
      ImGui::SetNextItemWidth(260.0f);
      ImGui::InputTextWithHint("##script_suggestion_search",
                               "Find function: type T, S, M...",
                               suggestionSearch, sizeof(suggestionSearch));
      const std::string suggestionFilter = suggestionSearch;
      ImGui::SameLine();
      ImGui::TextDisabled(
          "Choose a suggestion to append its template to the script.");
      ImGui::BeginChild("##script_suggestion_list", ImVec2(0, 92), true);
      int shownSuggestions = 0;
      for (const auto &suggestion : scriptSuggestions) {
        if (!suggestionFilter.empty() &&
            std::string(suggestion.name).find(suggestionFilter) ==
                std::string::npos &&
            std::string(suggestion.signature).find(suggestionFilter) ==
                std::string::npos)
          continue;
        if (ImGui::SmallButton(suggestion.name)) {
          size_t used = std::strlen(scriptBuffer);
          size_t capacity = sizeof(scriptBuffer);
          const char *snippet = suggestion.insert;
          const char *separator = (used > 0 && scriptBuffer[used - 1] != '\n' &&
                                   scriptBuffer[used - 1] != ';')
                                      ? "\n"
                                      : "";
          size_t sepLen = std::strlen(separator);
          size_t snippetLen = std::strlen(snippet);
          if (used + sepLen + snippetLen + 1 < capacity) {
            std::memcpy(scriptBuffer + used, separator, sepLen);
            std::memcpy(scriptBuffer + used + sepLen, snippet, snippetLen + 1);
          }
        }
        ImGui::SameLine();
        ImGui::TextDisabled("%s", suggestion.signature);
        if (ImGui::IsItemHovered())
          ImGui::SetTooltip("%s", suggestion.description);
        ++shownSuggestions;
      }
      if (shownSuggestions == 0)
        ImGui::TextDisabled("No matching built-in functions.");
      ImGui::EndChild();
      ImGui::InputTextMultiline("##logic_script", scriptBuffer,
                                sizeof(scriptBuffer), ImVec2(-1, 190),
                                ImGuiInputTextFlags_AllowTabInput);
      std::string defaultObject = "";
      if (scriptDomain == 0) {
        if (selectedObject >= 0 && selectedObject < (int)objects.size())
          defaultObject = objects[selectedObject].name;
      } else if (studio.selected2D >= 0 &&
                 studio.selected2D < (int)studio.sprites.size())
        defaultObject = studio.sprites[studio.selected2D].name;
      if (ImGui::Button("Compile Script")) {
        compiled = logic.CompileScript(scriptBuffer, defaultObject,
                                       scriptDomain ? MyLogic::Domain::TwoD
                                                    : MyLogic::Domain::ThreeD);
        lastScript = logic.ScriptSource();
        if (compiled)
          studio.Log("Logic script compiled successfully.");
        else
          for (const auto &e : logic.Errors())
            studio.Log("Script error: " + e);
      }
      ImGui::SameLine();
      ImGui::TextDisabled("Compiled behaviours: %zu", logic.ScriptEventCount());
      if (!logic.Errors().empty()) {
        ImGui::SeparatorText("Compile errors");
        for (const auto &e : logic.Errors())
          ImGui::TextColored(ImVec4(1.0f, 0.35f, 0.3f, 1.0f), "%s", e.c_str());
      }
      ImGui::SeparatorText("Example");
      ImGui::TextWrapped(
          "OnKey(\\\"R\\\", Shoot(\\\"Player\\\", \\\"Sphere\\\", 25, false)); "
          " |  "
          "OnKey(\\\"W\\\", MoveForward(\\\"Player\\\", 5));  |  "
          "Every(2, SpawnObject(\\\"Cube\\\"));");
      ImGui::EndTabItem();
    }
    if (ImGui::BeginTabItem("Function Library")) {
      ImGui::InputTextWithHint("##logic_search", "Search functions...", search,
                               sizeof(search));
      const std::string filter = search;
      for (const auto &fn : logic.functionNames)
        if (filter.empty() || fn.find(filter) != std::string::npos)
          ImGui::BulletText("%s", fn.c_str());
      const char *conditions[] = {"Always", "KeyHeld", "Collision",
                                  "DistanceLess", "Every"};
      for (const char *condition : conditions)
        if (filter.empty() ||
            std::string(condition).find(filter) != std::string::npos)
          ImGui::BulletText("Condition: %s", condition);
      ImGui::SeparatorText("Implemented in this build");
      ImGui::TextWrapped(
          "Movement, jump, dash, gravity toggles, look-direction projectile "
          "shooting, raycast target checks, delayed actions, teleport, stop "
          "movement, visibility toggles, transforms, spawning, physics, "
          "collision, timers, variables and tone playback.");
      ImGui::TextWrapped(
          "Examples: OnKey(\"SPACE\", Jump(\"Player\", 8));  OnKey(\"F\", "
          "Shoot(\"Player\", \"Sphere\", 25, true));  OnRaycast(\"Player\", "
          "\"Enemy\", 100, DestroyObject(\"Enemy\"));  Wait(1, PlayTone(660, "
          "0.1));");
      ImGui::TextWrapped(
          "Raycasts use the shooter's look direction and nearest object test. "
          "3D jump requires a grounded physics body. In 2D, jump uses sprite "
          "contact and gravity scale; the global 2D gravity switch must also "
          "be enabled.");
      ImGui::TextWrapped(
          "Path following, animation clips, file-based audio playback, torque "
          "and a general-purpose coroutine/sequence system are still future "
          "additions. C++ modules can register more functions with "
          "Runtime::RegisterFunction.");
      ImGui::EndTabItem();
    }
    ImGui::EndTabBar();
  }
  ImGui::End();
}

static bool LogicEventBelongsTo(const MyLogic::Event &event,
                                MyLogic::Domain domain,
                                const std::string &objectName) {
  if (event.domain != domain)
    return false;
  for (const auto &action : event.actions)
    if (action.target == objectName)
      return true;
  for (const auto &condition : event.conditions)
    if (condition.objectA == objectName || condition.objectB == objectName)
      return true;
  return false;
}

static void DrawInspectorBehaviours(MyLogic::Runtime &logic,
                                    MyLogic::Domain domain,
                                    const std::string &objectName,
                                    const std::vector<std::string> &names,
                                    const std::string &savePath) {
  if (!ImGui::CollapsingHeader("Behaviours", ImGuiTreeNodeFlags_DefaultOpen))
    return;

  ImGui::TextDisabled("Rules attached to this object");
  if (ImGui::Button("+ Add Behaviour", ImVec2(-1.0f, 27.0f))) {
    MyLogic::Event event;
    event.name = "New Event";
    event.domain = domain;

    MyLogic::Condition condition;
    condition.kind = MyLogic::ConditionKind::Collision;
    condition.objectA = objectName;
    event.conditions.push_back(condition);

    MyLogic::Action action;
    action.kind = MyLogic::ActionKind::MoveForward;
    action.target = objectName;
    action.value = 5.0f;
    event.actions.push_back(action);

    logic.visualEvents.push_back(std::move(event));
  }

  int shown = 0;
  for (size_t i = 0; i < logic.visualEvents.size(); ++i) {
    auto &event = logic.visualEvents[i];
    if (!LogicEventBelongsTo(event, domain, objectName))
      continue;

    ++shown;
    ImGui::PushID(static_cast<int>(i));
    // Event names are editable and can temporarily become empty while the
    // user selects/replaces the text. Never use that mutable name as the
    // ImGui tree-node ID: an empty label resolves to the window ID and asserts.
    const bool open = ImGui::TreeNode("Event##event_tree_node");
    ImGui::SameLine();
    const char *displayName =
        event.name.empty() ? "(Unnamed Event)" : event.name.c_str();
    ImGui::TextUnformatted(displayName);
    ImGui::SameLine();
    ImGui::Checkbox("##event_enabled", &event.enabled);

    if (open) {
      DrawLogicEventDetails(event, names, objectName);
      if (ImGui::Button("Remove Behaviour")) {
        logic.visualEvents.erase(logic.visualEvents.begin() +
                                 static_cast<long>(i));
        ImGui::TreePop();
        ImGui::PopID();
        break;
      }
      ImGui::TreePop();
    }
    ImGui::PopID();
  }

  if (shown == 0)
    ImGui::TextDisabled(
        "No behaviours yet. Add one to create a condition and actions.");

  if (ImGui::SmallButton("Save Rules")) {
    std::string error;
    if (!logic.Save(savePath, error))
      ImGui::OpenPopup("FunctionSaveError");
  }
  ImGui::SameLine();
  if (ImGui::SmallButton("Load Rules")) {
    std::string error;
    if (!logic.Load(savePath, objectName, domain, error))
      ImGui::OpenPopup("FunctionLoadError");
  }

  if (ImGui::BeginPopup("FunctionSaveError")) {
    ImGui::TextWrapped("Could not save the behaviour data. Check the Assets "
                       "folder and file permissions.");
    if (ImGui::Button("Close"))
      ImGui::CloseCurrentPopup();
    ImGui::EndPopup();
  }
  if (ImGui::BeginPopup("FunctionLoadError")) {
    ImGui::TextWrapped(
        "Could not load the behaviour data. Check Assets/behaviours.mylogic.");
    if (ImGui::Button("Close"))
      ImGui::CloseCurrentPopup();
    ImGui::EndPopup();
  }
}

// Main

// -----------------------------------------------------------------------------
// Native C++ workspace
// Creates real .h/.cpp gameplay classes inside the project and can invoke the
// project's existing CMake build. It deliberately does not pretend that a
// source file is hot-reloaded or attached to an object until runtime binding
// is implemented by the engine.
// -----------------------------------------------------------------------------
namespace FoundationCppWorkspace {
static bool IsIdentifier(const std::string &value) {
  if (value.empty() ||
      !(std::isalpha(static_cast<unsigned char>(value[0])) || value[0] == '_'))
    return false;
  for (unsigned char c : value)
    if (!(std::isalnum(c) || c == '_'))
      return false;
  return true;
}
static std::string ReadText(const fs::path &path) {
  std::ifstream in(path, std::ios::binary);
  if (!in)
    return {};
  std::ostringstream data;
  data << in.rdbuf();
  return data.str();
}
static bool WriteText(const fs::path &path, const std::string &value,
                      std::string &error) {
  std::error_code ec;
  fs::create_directories(path.parent_path(), ec);
  if (ec) {
    error = "Cannot create folder: " + ec.message();
    return false;
  }
  const fs::path temporary = path.string() + ".tmp";
  {
    std::ofstream out(temporary, std::ios::binary | std::ios::trunc);
    if (!out) {
      error = "Cannot write: " + temporary.string();
      return false;
    }
    out.write(value.data(), static_cast<std::streamsize>(value.size()));
    if (!out) {
      error = "Write failed: " + temporary.string();
      return false;
    }
  }
  fs::rename(temporary, path, ec);
  if (ec) {
    // Windows does not replace an existing destination with rename.
    ec.clear();
    fs::remove(path, ec);
    ec.clear();
    fs::rename(temporary, path, ec);
  }
  if (ec) {
    error = "Cannot finalize file: " + ec.message();
    return false;
  }
  error.clear();
  return true;
}
static std::string FoundationApiHeader() {
  return R"FOUNDATION(#pragma once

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
    bool HasActor() const noexcept { return actor_ != nullptr; }
    std::string GetActorName() const { return actor_ ? actor_->GetName() : std::string{}; }

    // Safe convenience wrappers. They do nothing when the script is not bound.
    Vector3 GetPosition() const { return actor_ ? actor_->GetPosition() : Vector3(0.0f); }
    Vector3 GetRotation() const { return actor_ ? actor_->GetRotation() : Vector3(0.0f); }
    Vector3 GetScale() const { return actor_ ? actor_->GetScale() : Vector3(1.0f); }
    Vector3 GetVelocity() const { return actor_ ? actor_->GetVelocity() : Vector3(0.0f); }
    Vector3 GetColor() const { return actor_ ? actor_->GetColor() : Vector3(1.0f); }
    float GetMetallic() const { return actor_ ? actor_->GetMetallic() : 0.0f; }
    float GetRoughness() const { return actor_ ? actor_->GetRoughness() : 1.0f; }
    void SetPosition(const Vector3& v) { if (actor_) actor_->SetPosition(v); }
    void SetRotation(const Vector3& v) { if (actor_) actor_->SetRotation(v); }
    void SetScale(const Vector3& v) { if (actor_) actor_->SetScale(v); }
    void SetVelocity(const Vector3& v) { if (actor_) actor_->SetVelocity(v); }
    void AddForce(const Vector3& v) { if (actor_) actor_->AddForce(v); }
    void Translate(const Vector3& v) { if (actor_) actor_->Translate(v); }
    void Rotate(const Vector3& degrees) { if (actor_) actor_->Rotate(degrees); }
    void SetVisible(bool visible) { if (actor_) actor_->SetVisible(visible); }
    void SetColor(const Vector3& color) { if (actor_) actor_->SetColor(color); }
    void SetMetallic(float value) { if (actor_) actor_->SetMetallic(glm::clamp(value, 0.0f, 1.0f)); }
    void SetRoughness(float value) { if (actor_) actor_->SetRoughness(glm::clamp(value, 0.04f, 1.0f)); }

    // Engine-side binding point. Scripts should not call this themselves.
    void BindActor(Actor* actor) noexcept { actor_ = actor; }
private:
    Actor* actor_ = nullptr;
};

namespace Math {
inline constexpr float Pi = 3.14159265358979323846f;
inline float Degrees(float radians) { return glm::degrees(radians); }
inline float Radians(float degrees) { return glm::radians(degrees); }
inline Vector3 Normalize(const Vector3& value) { return glm::length(value) > 0.00001f ? glm::normalize(value) : Vector3(0.0f); }
inline float Clamp(float value, float low, float high) { return glm::clamp(value, low, high); }
inline float Lerp(float a, float b, float t) { return glm::mix(a, b, glm::clamp(t, 0.0f, 1.0f)); }
}
} // namespace Foundation
)FOUNDATION";
}
static std::string HeaderTemplate(const std::string &name) {
  return "#pragma once\n\n"
         "#include <foundation/Foundation.h>\n\n"
         "class " +
         name +
         " final : public Foundation::Script {\n"
         "public:\n"
         "    void OnCreate() override;\n"
         "    void OnUpdate(float deltaTime) override;\n"
         "    void OnDestroy() override;\n"
         "};\n";
}
static std::string SourceTemplate(const std::string &name) {
  return "#include \"" + name +
         ".h\"\n\n"
         "void " +
         name +
         "::OnCreate() {\n"
         "    // Runs once when the engine starts this script.\n"
         "    if (HasActor()) {\n"
         "        SetVisible(true);\n"
         "    }\n"
         "}\n\n"
         "void " +
         name +
         "::OnUpdate(float deltaTime) {\n"
         "    // Example: move gently along the Z axis.\n"
         "    // Translate({0.0f, 0.0f, 1.0f * deltaTime});\n"
         "    (void)deltaTime;\n"
         "}\n\n"
         "void " +
         name +
         "::OnDestroy() {\n"
         "    // Runs when this script is stopped.\n"
         "}\n";
}
static bool GenerateVSCodeProject(std::string &error) {
  const std::string api = FoundationApiHeader();
  const std::string tasks = R"JSON({
  "version": "2.0.0",
  "tasks": [
    {
      "label": "Foundation: Configure",
      "type": "shell",
      "command": "cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON",
      "problemMatcher": []
    },
    {
      "label": "Foundation: Build",
      "type": "shell",
      "command": "cmake --build build --parallel 4",
      "dependsOn": "Foundation: Configure",
      "group": { "kind": "build", "isDefault": true },
      "problemMatcher": ["$gcc"]
    },
    {
      "label": "Foundation: Run",
      "type": "shell",
      "command": "./build/bin/foundation",
      "dependsOn": "Foundation: Build",
      "problemMatcher": []
    },
    {
      "label": "Foundation: Clean",
      "type": "shell",
      "command": "cmake --build build --target clean",
      "problemMatcher": []
    }
  ]
})JSON";
  const std::string cpp = R"JSON({
  "configurations": [{
    "name": "Linux",
    "includePath": ["${workspaceFolder}/include", "${workspaceFolder}/**"],
    "defines": ["GLM_ENABLE_EXPERIMENTAL"],
    "compilerPath": "/usr/bin/g++",
    "cStandard": "c17",
    "cppStandard": "c++17",
    "intelliSenseMode": "linux-gcc-x64",
    "compileCommands": "${workspaceFolder}/build/compile_commands.json"
  }],
  "version": 4
})JSON";
  const std::string settings = R"JSON({
  "C_Cpp.default.cppStandard": "c++17",
  "files.associations": { "*.h": "cpp", "*.cpp": "cpp" },
  "editor.formatOnSave": true,
  "editor.tabSize": 4,
  "editor.insertSpaces": true,
  "C_Cpp.errorSquiggles": "enabled",
  "cmake.configureOnOpen": true
})JSON";
  const std::string launch = R"JSON({
  "version": "0.2.0",
  "configurations": [{
    "name": "Foundation Engine (GDB)",
    "type": "cppdbg",
    "request": "launch",
    "program": "${workspaceFolder}/build/bin/foundation",
    "args": [],
    "stopAtEntry": false,
    "cwd": "${workspaceFolder}",
    "environment": [],
    "externalConsole": false,
    "MIMode": "gdb",
    "setupCommands": [{ "description": "Enable GDB pretty printing", "text": "-enable-pretty-printing", "ignoreFailures": true }],
    "preLaunchTask": "Foundation: Build"
  }]
})JSON";
  const std::string extensions = R"JSON({
  "recommendations": ["ms-vscode.cpptools", "ms-vscode.cmake-tools", "twxs.cmake"]
})JSON";
  const std::string clangFormat = R"FMT(BasedOnStyle: LLVM
IndentWidth: 4
ColumnLimit: 100
BreakBeforeBraces: Attach
AllowShortFunctionsOnASingleLine: Empty
SortIncludes: CaseSensitive
)FMT";
  const std::string gitignore = R"GIT(build/
.vscode/.browse.VC.db*
.vscode/ipch/
*.o
*.a
*.so
)GIT";
  if (!WriteText("include/foundation/Foundation.h", api, error))
    return false;
  if (!WriteText(".vscode/tasks.json", tasks, error))
    return false;
  if (!WriteText(".vscode/c_cpp_properties.json", cpp, error))
    return false;
  if (!WriteText(".vscode/settings.json", settings, error))
    return false;
  if (!WriteText(".vscode/launch.json", launch, error))
    return false;
  if (!WriteText(".vscode/extensions.json", extensions, error))
    return false;
  if (!WriteText(".clang-format", clangFormat, error))
    return false;
  if (!WriteText(".gitignore", gitignore, error))
    return false;
  const std::string workspace = R"JSON({
  "folders": [{ "path": "." }],
  "settings": { "C_Cpp.default.cppStandard": "c++17" }
}
)JSON";
  if (!WriteText("Foundation.code-workspace", workspace, error))
    return false;
  error.clear();
  return true;
}
static bool EnsureCMakeIntegration(std::string &error) {
  const fs::path cmakePath = fs::current_path() / "CMakeLists.txt";
  const std::string original = ReadText(cmakePath);
  if (original.empty()) {
    error = "CMakeLists.txt was not found or is empty in the project root.";
    return false;
  }
  const std::string marker = "# FOUNDATION_NATIVE_GAMEPLAY_SOURCES";
  if (original.find(marker) != std::string::npos) {
    if (original.find("${CMAKE_CURRENT_SOURCE_DIR}/include") !=
        std::string::npos) {
      error.clear();
      return true;
    }
    static const std::regex targetPattern(
        R"(target_sources\s*\(\s*([A-Za-z_][A-Za-z0-9_]*))", std::regex::icase);
    std::smatch existingTarget;
    if (!std::regex_search(original, existingTarget, targetPattern)) {
      error = "Found the Foundation source marker, but could not identify its "
              "target.";
      return false;
    }
    std::string repaired =
        original + "\ntarget_include_directories(" + existingTarget[1].str() +
        " PRIVATE \"${CMAKE_CURRENT_SOURCE_DIR}/include\")\n";
    return WriteText(cmakePath, repaired, error);
  }
  static const std::regex executablePattern(
      R"(add_executable\s*\(\s*([A-Za-z_][A-Za-z0-9_]*))", std::regex::icase);
  static const std::regex libraryPattern(
      R"(add_library\s*\(\s*([A-Za-z_][A-Za-z0-9_]*))", std::regex::icase);
  std::smatch match;
  if (!std::regex_search(original, match, executablePattern) &&
      !std::regex_search(original, match, libraryPattern)) {
    error = "Could not identify an add_executable/add_library target in "
            "CMakeLists.txt.";
    return false;
  }
  const std::string target = match[1].str();
  std::string updated = original;
  updated += "\n\n" + marker + "\n";
  updated +=
      "file(GLOB_RECURSE FOUNDATION_GAMEPLAY_SOURCES CONFIGURE_DEPENDS\n";
  updated += "    \"${CMAKE_CURRENT_SOURCE_DIR}/Scripts/*.cpp\")\n";
  updated +=
      "target_sources(" + target + " PRIVATE ${FOUNDATION_GAMEPLAY_SOURCES})\n";
  updated += "target_include_directories(" + target +
             " PRIVATE \"${CMAKE_CURRENT_SOURCE_DIR}/include\")\n";
  return WriteText(cmakePath, updated, error);
}
static bool VSCodeAvailable() {
  return std::system("command -v code >/dev/null 2>&1") == 0;
}
static bool OpenInVSCode(const std::string &path) {
  if (!VSCodeAvailable())
    return false;
  const std::string command =
      "code --reuse-window \"" + path + "\" >/dev/null 2>&1 &";
  return std::system(command.c_str()) == 0;
}
static bool OpenInExternalEditor(const std::string &path, int editor) {
  const char *commands[] = {"code --reuse-window", "codium", "clion", "subl",
                            "qtcreator",           "devenv"};
  if (editor < 0 || editor >= IM_ARRAYSIZE(commands))
    return false;
#if !defined(_WIN32)
  if (editor == 5)
    return false;
#endif
#if defined(_WIN32)
  const std::string openPath = editor == 5 ? "CMakeLists.txt" : path;
  const std::string command =
      std::string("start \"\" ") + commands[editor] + " \"" + openPath + "\"";
#else
  const std::string command =
      std::string(commands[editor]) + " \"" + path + "\" >/dev/null 2>&1 &";
#endif
  return std::system(command.c_str()) == 0;
}
static void Draw(MyLogic::Runtime &logic, Studio &studio) {
  static char className[96] = "PlayerController";
  static std::string activeClass;
  static std::string editorPath;
  static std::array<char, 262144> editorBuffer{};
  static int selectedExternalEditor = 0;
  static std::string status =
      "Built-in source editor ready. External editor integration is optional.";
  if (!ImGui::Begin("C++ Workspace")) {
    ImGui::End();
    return;
  }
  ImGui::TextDisabled("MyLogic behaviour rules available: %zu",
                      logic.visualEvents.size());
  const fs::path scriptsDir = fs::current_path() / "Scripts";
  ImGui::TextDisabled("Native C++ source workspace | Project: %s",
                      fs::current_path().string().c_str());
  const char *editorNames[] = {"VS Code",      "VSCodium",   "CLion",
                               "Sublime Text", "Qt Creator", "Visual Studio"};
  ImGui::SetNextItemWidth(180.0f);
  ImGui::Combo("External editor", &selectedExternalEditor, editorNames,
               IM_ARRAYSIZE(editorNames));
  if (ImGui::Button("Prepare VS Code project")) {
    std::string error;
    if (EnsureCMakeIntegration(error) && GenerateVSCodeProject(error))
      status =
          "VS Code files generated and CMake linked to Scripts/ + include/.";
    else
      status = error;
  }
  ImGui::SameLine();
  if (ImGui::Button("Open in selected editor")) {
    std::string error;
    if (EnsureCMakeIntegration(error) && GenerateVSCodeProject(error)) {
      const bool opened = OpenInExternalEditor("Foundation.code-workspace",
                                               selectedExternalEditor);
      status = opened ? std::string("Opened Foundation.code-workspace in ") +
                            editorNames[selectedExternalEditor] + "."
                      : "Selected editor command was not found or could not "
                        "open the workspace.";
    } else
      status = error;
  }
  ImGui::SameLine();
  if (ImGui::Button("Open Scripts folder")) {
    std::error_code ec;
    fs::create_directories(scriptsDir, ec);
    const bool opened = OpenInExternalEditor("Scripts", selectedExternalEditor);
    status = opened ? std::string("Opened Scripts/ in ") +
                          editorNames[selectedExternalEditor] + "."
                    : "Selected editor command was not found.";
  }
  ImGui::SameLine();
  if (ImGui::Button("Open Foundation.h")) {
    std::string error;
    if (WriteText("include/foundation/Foundation.h", FoundationApiHeader(),
                  error))
      status = OpenInExternalEditor("include/foundation/Foundation.h",
                                    selectedExternalEditor)
                   ? "Opened the public API header in the selected editor."
                   : "Header generated, but the selected editor command was "
                     "not found.";
    else
      status = error;
  }
  ImGui::Separator();
  ImGui::Text("New gameplay class");
  ImGui::SetNextItemWidth(220.0f);
  ImGui::InputText("Class name", className, sizeof(className));
  ImGui::SameLine();
  if (ImGui::Button("Create .h + .cpp")) {
    const std::string name = className;
    if (!IsIdentifier(name))
      status = "Invalid class name. Use C++ identifier characters only.";
    else {
      std::error_code ec;
      fs::create_directories(scriptsDir, ec);
      const fs::path h = scriptsDir / (name + ".h");
      const fs::path cpp = scriptsDir / (name + ".cpp");
      if (ec)
        status = "Could not create Scripts folder: " + ec.message();
      else if (fs::exists(h) || fs::exists(cpp))
        status =
            "That class already exists. Open it instead of overwriting it.";
      else {
        std::string error;
        if (EnsureCMakeIntegration(error) && GenerateVSCodeProject(error) &&
            WriteText(h, HeaderTemplate(name), error) &&
            WriteText(cpp, SourceTemplate(name), error)) {
          activeClass = name;
          const bool opened = OpenInExternalEditor("Scripts/" + name + ".cpp",
                                                   selectedExternalEditor);
          status = opened ? std::string("Created the class and opened it in ") +
                                editorNames[selectedExternalEditor] + "."
                          : "Created the class. The selected editor command "
                            "was not found; use the built-in editor below.";
        } else
          status = error;
      }
    }
  }
  ImGui::SameLine();
  if (ImGui::Button("Refresh classes")) {
    activeClass.clear();
  }
  ImGui::Separator();
  std::vector<std::string> classes;
  std::error_code iterError;
  if (fs::exists(scriptsDir, iterError)) {
    for (fs::directory_iterator
             it(scriptsDir, fs::directory_options::skip_permission_denied,
                iterError),
         end;
         it != end && !iterError; it.increment(iterError)) {
      if (it->is_regular_file() && it->path().extension() == ".h")
        classes.push_back(it->path().stem().string());
    }
  }
  std::sort(classes.begin(), classes.end());
  ImGui::Text("Classes");
  ImGui::BeginChild("CppClassList", ImVec2(190, 180), true);
  for (const auto &name : classes) {
    if (ImGui::Selectable(name.c_str(), activeClass == name))
      activeClass = name;
  }
  ImGui::EndChild();
  ImGui::SameLine();
  ImGui::BeginChild("VSCodeScriptInfo", ImVec2(0, 180), false);
  if (!activeClass.empty() && IsIdentifier(activeClass)) {
    ImGui::Text("Selected class: %s", activeClass.c_str());
    ImGui::TextDisabled("Scripts/%s.h", activeClass.c_str());
    if (ImGui::Button("Load header")) {
      const fs::path path = scriptsDir / (activeClass + ".h");
      const std::string content = ReadText(path);
      editorBuffer.fill(0);
      std::snprintf(editorBuffer.data(), editorBuffer.size(), "%s",
                    content.c_str());
      editorPath = path.string();
      status = "Loaded header into the built-in editor.";
    }
    ImGui::SameLine();
    if (ImGui::Button("Load source")) {
      const fs::path path = scriptsDir / (activeClass + ".cpp");
      const std::string content = ReadText(path);
      editorBuffer.fill(0);
      std::snprintf(editorBuffer.data(), editorBuffer.size(), "%s",
                    content.c_str());
      editorPath = path.string();
      status = "Loaded source into the built-in editor.";
    }
  } else {
    ImGui::TextWrapped("Select a class. Source editing is available here or in "
                       "an external editor.");
  }
  ImGui::EndChild();
  ImGui::Separator();
  ImGui::Text("Built-in C++ editor");
  ImGui::TextDisabled("%s", editorPath.empty() ? "No file loaded"
                                               : editorPath.c_str());
  if (ImGui::Button("Save source file") && !editorPath.empty()) {
    std::string error;
    if (WriteText(editorPath, std::string(editorBuffer.data()), error))
      status = "Saved " + editorPath;
    else
      status = error;
  }
  ImGui::SameLine();
  if (ImGui::Button("Open selected .cpp") && !activeClass.empty()) {
    const fs::path path = scriptsDir / (activeClass + ".cpp");
    const std::string content = ReadText(path);
    editorBuffer.fill(0);
    std::snprintf(editorBuffer.data(), editorBuffer.size(), "%s",
                  content.c_str());
    editorPath = path.string();
    status = "Loaded " + editorPath;
  }
  ImGui::InputTextMultiline("##FoundationBuiltinCppEditor", editorBuffer.data(),
                            editorBuffer.size(), ImVec2(-1.0f, 300.0f),
                            ImGuiInputTextFlags_AllowTabInput);
  ImGui::Separator();
  ImGui::Text("Build");
  if (ImGui::Button("Build CMake project")) {
    std::error_code ec;
    if (!fs::exists("CMakeLists.txt"))
      status = "CMakeLists.txt was not found in the current project folder.";
    else {
      std::string integrationError;
      if (!EnsureCMakeIntegration(integrationError))
        status = integrationError;
      else {
        fs::create_directories("build", ec);
        if (ec)
          status = "Cannot create build folder: " + ec.message();
        else {
          // Fixed command and fixed log path: no user-provided shell text is
          // interpolated.
          const int result = std::system(
              "cmake -S . -B build > build/foundation_cpp_build.log 2>&1 && "
              "cmake --build build --parallel 4 >> "
              "build/foundation_cpp_build.log 2>&1");
          const std::string log = ReadText("build/foundation_cpp_build.log");
          status = result == 0
                       ? "Build succeeded. Native Scripts/*.cpp files are "
                         "included in the engine target."
                       : "Build failed. Open build/foundation_cpp_build.log "
                         "for compiler output.";
          if (!log.empty())
            studio.Log(status);
        }
      }
    }
  }
  ImGui::SameLine();
  if (ImGui::Button("Open build log")) {
    const std::string log = ReadText("build/foundation_cpp_build.log");
    if (log.empty())
      status = "No build log yet.";
    else
      studio.Log("Build log:\n" + log.substr(0, 12000));
  }
  ImGui::TextWrapped("Status: %s", status.c_str());
  ImGui::TextWrapped(
      "Workflow: create/edit Scripts/*.h and Scripts/*.cpp here or in an "
      "external editor -> build with the Foundation: Build task. Include "
      "<foundation/Foundation.h>. Scripts inherit Foundation::Script and "
      "receive safe actor helper methods when the runtime binds them. Runtime "
      "attachment, reflection, live recompilation and hot reload are still "
      "future integration work; compiling a script does not attach it to a "
      "scene object yet.");
  ImGui::End();
}
} // namespace FoundationCppWorkspace
bool g_ShowFPS = true;
int main(int argc, char **argv) {
  (void)argc;
  (void)argv;

  // --------------------------------------------------------
  // SDL
  // --------------------------------------------------------

  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);

  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);

  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

  SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

  SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

  if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_AUDIO)) {
    std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());

    return 1;
  }

  SDL_Window *window =
      SDL_CreateWindow("MyEngine | Original Features + Modules", START_W,
                       START_H, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);

  if (!window) {
    std::fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());

    SDL_Quit();

    return 1;
  }

  SDL_GLContext glContext = SDL_GL_CreateContext(window);

  if (!glContext) {
    std::fprintf(stderr, "SDL_GL_CreateContext failed: %s\n", SDL_GetError());

    SDL_DestroyWindow(window);
    SDL_Quit();

    return 1;
  }

  SDL_GL_MakeCurrent(window, glContext);

  SDL_GL_SetSwapInterval(1);

  // --------------------------------------------------------
  // GLAD
  // --------------------------------------------------------

  int version = gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress);

  if (!version) {
    std::fprintf(stderr, "GLAD failed to load OpenGL.\n");

    SDL_GL_DestroyContext(glContext);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 1;
  }

  std::printf("OpenGL: %s\n", glGetString(GL_VERSION));

  std::printf("Renderer: %s\n", glGetString(GL_RENDERER));

  // --------------------------------------------------------
  // OpenGL
  // --------------------------------------------------------

  glEnable(GL_DEPTH_TEST);

  glEnable(GL_CULL_FACE);

  glCullFace(GL_BACK);

  glFrontFace(GL_CCW);

  GLuint shader = CreateShaderProgram();

  GLuint gizmoShader = glCreateProgram();
  {
    GLuint vs = CompileShader(GL_VERTEX_SHADER, GizmoVertexShaderSource);
    GLuint fs = CompileShader(GL_FRAGMENT_SHADER, GizmoFragmentShaderSource);
    glAttachShader(gizmoShader, vs);
    glAttachShader(gizmoShader, fs);
    glLinkProgram(gizmoShader);
    glDeleteShader(vs);
    glDeleteShader(fs);
  }

  GLuint skyboxShader = glCreateProgram();
  {
    GLuint vs = CompileShader(GL_VERTEX_SHADER, SkyboxVertexShaderSource);
    GLuint fs = CompileShader(GL_FRAGMENT_SHADER, SkyboxFragmentShaderSource);
    glAttachShader(skyboxShader, vs);
    glAttachShader(skyboxShader, fs);
    glLinkProgram(skyboxShader);
    glDeleteShader(vs);
    glDeleteShader(fs);
  }

  MeshGPU cube = MakeMesh(PrimitiveType::Cube);
  MeshGPU sphere = MakeMesh(PrimitiveType::Sphere);
  MeshGPU cylinder = MakeMesh(PrimitiveType::Cylinder);
  MeshGPU cone = MakeMesh(PrimitiveType::Cone);
  MeshGPU plane = MakeMesh(PrimitiveType::Plane);
  MeshGPU terrain; // Legacy single-mesh placeholder; infinite world renders
                   // from gWorldChunks.

  gWorldSettings = InfiniteWorldSettings{};
  ResetPhysics2DWorld();
  gBiomes = MakeDefaultBiomes();

  GLuint skyboxVAO = 0;
  glGenVertexArrays(1, &skyboxVAO);

  // --------------------------------------------------------
  // ImGui
  // --------------------------------------------------------

  IMGUI_CHECKVERSION();

  ImGui::CreateContext();

  ImGuiIO &io = ImGui::GetIO();

  io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

  io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

  ImGui::StyleColorsDark();
  {
    // Foundation visual system: graphite surfaces, cool slate borders,
    // and a restrained teal accent. Keep contrast high without neon UI.
    ImGuiStyle &style = ImGui::GetStyle();
    style.WindowRounding = 7.0f;
    style.ChildRounding = 6.0f;
    style.FrameRounding = 5.0f;
    style.PopupRounding = 7.0f;
    style.GrabRounding = 5.0f;
    style.TabRounding = 5.0f;
    style.ScrollbarRounding = 8.0f;
    style.WindowBorderSize = 1.0f;
    style.ChildBorderSize = 1.0f;
    style.PopupBorderSize = 1.0f;
    style.FrameBorderSize = 0.0f;
    style.WindowPadding = ImVec2(12.0f, 11.0f);
    style.FramePadding = ImVec2(9.0f, 6.0f);
    style.ItemSpacing = ImVec2(9.0f, 7.0f);
    style.ItemInnerSpacing = ImVec2(7.0f, 5.0f);
    style.CellPadding = ImVec2(7.0f, 5.0f);
    style.IndentSpacing = 18.0f;
    style.ScrollbarSize = 13.0f;
    style.GrabMinSize = 10.0f;
    ImVec4 *c = style.Colors;
    c[ImGuiCol_Text] = ImVec4(0.88f, 0.92f, 0.95f, 1.00f);
    c[ImGuiCol_TextDisabled] = ImVec4(0.43f, 0.50f, 0.56f, 1.00f);
    c[ImGuiCol_WindowBg] = ImVec4(0.075f, 0.087f, 0.105f, 1.00f);
    c[ImGuiCol_ChildBg] = ImVec4(0.090f, 0.105f, 0.125f, 1.00f);
    c[ImGuiCol_PopupBg] = ImVec4(0.105f, 0.122f, 0.145f, 0.98f);
    c[ImGuiCol_Border] = ImVec4(0.19f, 0.23f, 0.27f, 0.75f);
    c[ImGuiCol_BorderShadow] = ImVec4(0.02f, 0.025f, 0.03f, 0.35f);
    c[ImGuiCol_FrameBg] = ImVec4(0.13f, 0.155f, 0.18f, 1.00f);
    c[ImGuiCol_FrameBgHovered] = ImVec4(0.17f, 0.23f, 0.25f, 1.00f);
    c[ImGuiCol_FrameBgActive] = ImVec4(0.16f, 0.29f, 0.30f, 1.00f);
    c[ImGuiCol_TitleBg] = ImVec4(0.065f, 0.078f, 0.095f, 1.00f);
    c[ImGuiCol_TitleBgActive] = ImVec4(0.09f, 0.12f, 0.14f, 1.00f);
    c[ImGuiCol_MenuBarBg] = ImVec4(0.085f, 0.10f, 0.12f, 1.00f);
    c[ImGuiCol_ScrollbarBg] = ImVec4(0.06f, 0.07f, 0.085f, 0.55f);
    c[ImGuiCol_ScrollbarGrab] = ImVec4(0.24f, 0.30f, 0.34f, 1.00f);
    c[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.31f, 0.42f, 0.44f, 1.00f);
    c[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.20f, 0.61f, 0.58f, 1.00f);
    c[ImGuiCol_CheckMark] = ImVec4(0.32f, 0.82f, 0.75f, 1.00f);
    c[ImGuiCol_SliderGrab] = ImVec4(0.25f, 0.69f, 0.64f, 1.00f);
    c[ImGuiCol_SliderGrabActive] = ImVec4(0.38f, 0.88f, 0.78f, 1.00f);
    c[ImGuiCol_Button] = ImVec4(0.15f, 0.21f, 0.23f, 1.00f);
    c[ImGuiCol_ButtonHovered] = ImVec4(0.20f, 0.36f, 0.35f, 1.00f);
    c[ImGuiCol_ButtonActive] = ImVec4(0.16f, 0.48f, 0.44f, 1.00f);
    c[ImGuiCol_Header] = ImVec4(0.14f, 0.22f, 0.24f, 1.00f);
    c[ImGuiCol_HeaderHovered] = ImVec4(0.18f, 0.33f, 0.33f, 1.00f);
    c[ImGuiCol_HeaderActive] = ImVec4(0.17f, 0.43f, 0.41f, 1.00f);
    c[ImGuiCol_Separator] = ImVec4(0.20f, 0.25f, 0.29f, 0.85f);
    c[ImGuiCol_SeparatorHovered] = ImVec4(0.25f, 0.66f, 0.61f, 0.78f);
    c[ImGuiCol_SeparatorActive] = ImVec4(0.31f, 0.82f, 0.74f, 1.00f);
    c[ImGuiCol_ResizeGrip] = ImVec4(0.20f, 0.55f, 0.52f, 0.25f);
    c[ImGuiCol_ResizeGripHovered] = ImVec4(0.25f, 0.72f, 0.66f, 0.70f);
    c[ImGuiCol_ResizeGripActive] = ImVec4(0.32f, 0.84f, 0.76f, 0.95f);
    c[ImGuiCol_Tab] = ImVec4(0.105f, 0.135f, 0.155f, 1.00f);
    c[ImGuiCol_TabHovered] = ImVec4(0.20f, 0.39f, 0.37f, 1.00f);
    c[ImGuiCol_TabSelected] = ImVec4(0.15f, 0.29f, 0.29f, 1.00f);
    c[ImGuiCol_DockingPreview] = ImVec4(0.25f, 0.75f, 0.68f, 0.35f);
    c[ImGuiCol_DockingEmptyBg] = ImVec4(0.055f, 0.065f, 0.08f, 1.00f);
    c[ImGuiCol_NavHighlight] = ImVec4(0.35f, 0.85f, 0.77f, 1.00f);
  }

  ImGui_ImplSDL3_InitForOpenGL(window, glContext);

  ImGui_ImplOpenGL3_Init("#version 450");

  gAudio.Init();

  // --------------------------------------------------------
  // Scene
  // --------------------------------------------------------

  std::vector<SceneObject> objects;

  SceneObject cubeObject;

  cubeObject.name = "Cube";

  cubeObject.transform.position = glm::vec3(0.0f, 1.0f, 0.0f);

  cubeObject.transform.scale = glm::vec3(1.0f);

  cubeObject.color = glm::vec3(0.35f, 0.65f, 0.95f);

  objects.push_back(cubeObject);

  SceneObject sphereObject;
  sphereObject.name = "Sphere";
  sphereObject.primitive = PrimitiveType::Sphere;
  sphereObject.transform.position = glm::vec3(3.0f, 1.0f, 0.0f);
  sphereObject.color = glm::vec3(0.95f, 0.45f, 0.25f);
  objects.push_back(sphereObject);

  SceneObject cylinderObject;
  cylinderObject.name = "Cylinder";
  cylinderObject.primitive = PrimitiveType::Cylinder;
  cylinderObject.transform.position = glm::vec3(-3.0f, 1.0f, 0.0f);
  cylinderObject.color = glm::vec3(0.35f, 0.9f, 0.5f);
  objects.push_back(cylinderObject);

  SceneObject coneObject;
  coneObject.name = "Cone";
  coneObject.primitive = PrimitiveType::Cone;
  coneObject.transform.position = glm::vec3(0.0f, 1.0f, -3.0f);
  coneObject.color = glm::vec3(0.9f, 0.7f, 0.25f);
  objects.push_back(coneObject);

  SceneObject planeObject;
  planeObject.name = "Plane";
  planeObject.primitive = PrimitiveType::Plane;
  planeObject.transform.position = glm::vec3(0.0f, 0.0f, 3.0f);
  planeObject.transform.scale = glm::vec3(1.0f);
  planeObject.color = glm::vec3(0.30f, 0.34f, 0.40f);
  objects.push_back(planeObject);

  // The infinite terrain is represented by one editor object. Its actual
  // geometry is streamed as world chunks, so the Hierarchy does not fill up
  // with thousands of terrain pieces.
  SceneObject terrainObject;
  terrainObject.name = "Infinite Terrain";
  terrainObject.primitive = PrimitiveType::Terrain;
  terrainObject.transform.position = glm::vec3(0.0f);
  terrainObject.color = glm::vec3(1.0f);
  terrainObject.localBoundsMin = glm::vec3(-1.0e6f);
  terrainObject.localBoundsMax = glm::vec3(1.0e6f);
  objects.push_back(terrainObject);

  int selectedObject = 0;
  int hoveredObject = -1;

  for (int i = 0; i < static_cast<int>(objects.size()); ++i)
    objects[i].selected = (i == selectedObject);
  // Temporary keyboard transform mode:
  // 1 = Move, 2 = Rotate, 3 = Scale, 4 = Camera.
  int transformMode = 4;

  // --------------------------------------------------------
  // Editor camera
  // --------------------------------------------------------

  EditorCamera camera;

  UpdateInfiniteWorld(camera, true);

  // Initialize the three modular systems using the EXISTING OpenGL
  // context and ImGui instance. No second SDL window or main() is created.
  Studio studio;
  MyLogic::Runtime logic;
  studio.Log("Original terrain and 3D scene preserved; modules ready.");
  const bool canvasReady = Engine2D::Init(studio);
  const bool modelReady = Engine3D::Init(studio);
  const bool assetsReady = Assets::Init(studio);
  if (!canvasReady || !modelReady || !assetsReady)
    studio.Log("One or more editor modules failed to initialize.");
  bool showModules = true;
  bool showAssets = true;
  bool showLegacyPanels = false; // Retained for source compatibility; legacy
                                 // duplicate panels are disabled.

  // The Scene panel is an ImGui window, so its 3D view must be
  // rendered into its own framebuffer instead of directly into
  // the main window framebuffer.
  SceneFramebuffer sceneFramebuffer;

  bool running = true;
  bool firstPersonRelativeMouseEnabled = false;

  Uint64 previousCounter = SDL_GetPerformanceCounter();

  // --------------------------------------------------------
  // Main loop
  // --------------------------------------------------------

  while (running) {
    Uint64 currentCounter = SDL_GetPerformanceCounter();

    float deltaTime = static_cast<float>(currentCounter - previousCounter) /
                      static_cast<float>(SDL_GetPerformanceFrequency());

    previousCounter = currentCounter;

    deltaTime = ClampF(deltaTime, 0.0f, 0.1f);

    // Apply parent transforms before editor interaction and rendering.
    ApplySceneHierarchy(objects);

    // ----------------------------------------------------
    // Events
    // ----------------------------------------------------

    SDL_Event event;

    while (SDL_PollEvent(&event)) {
      // During first-person play, keep gameplay mouse input away from ImGui.
      // SDL relative mode still delivers the raw motion events to the camera
      // systems below, but editor widgets must not receive mouse hover/clicks.
      const bool suppressImGuiMouse =
          firstPersonRelativeMouseEnabled &&
          (event.type == SDL_EVENT_MOUSE_MOTION ||
           event.type == SDL_EVENT_MOUSE_BUTTON_DOWN ||
           event.type == SDL_EVENT_MOUSE_BUTTON_UP ||
           event.type == SDL_EVENT_MOUSE_WHEEL);
      if (!suppressImGuiMouse)
        ImGui_ImplSDL3_ProcessEvent(&event);

      Engine2D::Event(studio, event);
      Engine3D::Event(studio, event);

      // Add Camera (the original scene camera system) receives raw SDL
      // relative motion while its First Person controller is active.
      if (event.type == SDL_EVENT_MOUSE_MOTION && gPlayMode.playing &&
          gPlayMode.activeCameraObject >= 0 &&
          gPlayMode.activeCameraObject < static_cast<int>(objects.size())) {
        const SceneObject &activeCamera = objects[gPlayMode.activeCameraObject];
        if (activeCamera.isCamera && activeCamera.camera.enabled &&
            activeCamera.camera.controller ==
                CameraControllerType::FirstPerson) {
          gSceneFirstPersonMouseDelta +=
              glm::vec2(event.motion.xrel, event.motion.yrel);
        }
      }

      // Shift+Q replaces Escape as the Play Mode stop shortcut.
      if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat &&
          event.key.key == SDLK_Q && (event.key.mod & SDL_KMOD_SHIFT) != 0 &&
          gPlayMode.playing) {
        ExitPlayMode(objects, studio);
        logic.ResetPlayState();
        gSceneFirstPersonMouseDelta = glm::vec2(0.0f);
      }

      if (event.type == SDL_EVENT_DROP_FILE && event.drop.data)
        Assets::AcceptDrop(studio, event.drop.data);

      if (event.type == SDL_EVENT_QUIT) {
        running = false;
      }

      if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
        running = false;
      }
    }

    // ----------------------------------------------------
    // ImGui frame
    // ----------------------------------------------------

    ImGui_ImplOpenGL3_NewFrame();

    ImGui_ImplSDL3_NewFrame();

    if (firstPersonRelativeMouseEnabled) {
      ImGuiIO &io = ImGui::GetIO();
      // An invalid mouse position prevents stale hover state from lighting up
      // editor buttons while SDL owns the pointer for first-person look.
      io.AddMousePosEvent(-FLT_MAX, -FLT_MAX);
      for (int button = 0; button < 5; ++button)
        io.AddMouseButtonEvent(button, false);
    }

    ImGui::NewFrame();

    // FPS calculation
    static float fpsTimer = 0.0f;
    static int fpsFrames = 0;
    static float currentFPS = 0.0f;
    static float frameTimeMs = 0.0f;

    frameTimeMs = deltaTime * 1000.0f;
    fpsTimer += deltaTime;
    fpsFrames++;

    if (fpsTimer >= 0.5f) {
      currentFPS = fpsFrames / fpsTimer;
      fpsTimer = 0.0f;
      fpsFrames = 0;
    }

    // Modular systems share this frame and the original Play/Stop state.
    studio.playing = gPlayMode.playing;
    Engine2D::Update(studio, deltaTime);
    Engine3D::Update(studio, deltaTime);
    Assets::Update(studio, deltaTime);

    // ----------------------------------------------------
    // Full editor dockspace
    // ----------------------------------------------------

    ImGuiViewport *viewport = ImGui::GetMainViewport();

    ImGui::SetNextWindowPos(viewport->WorkPos);

    ImGui::SetNextWindowSize(viewport->WorkSize);

    ImGui::SetNextWindowViewport(viewport->ID);

    ImGuiWindowFlags editorFlags =
        ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus |
        ImGuiWindowFlags_MenuBar;

    ImGui::Begin("Engine Editor", nullptr, editorFlags);

    // Build a stable Unity-style default dock layout the first time the
    // editor opens. The layout can still be rearranged by ImGui docking.
    static bool dockLayoutBuilt = false;
    ImGuiID dockspaceID = ImGui::GetID("EngineDockspace_LayoutV2");
    if (!dockLayoutBuilt && ImGui::DockBuilderGetNode(dockspaceID) == nullptr) {
      dockLayoutBuilt = true;
      ImGui::DockBuilderRemoveNode(dockspaceID);
      ImGui::DockBuilderAddNode(dockspaceID, ImGuiDockNodeFlags_DockSpace);
      ImGui::DockBuilderSetNodeSize(dockspaceID,
                                    ImGui::GetMainViewport()->WorkSize);

      // Layout V2: a narrow scene tree and asset shelf on the left,
      // a large working viewport in the middle, Inspector on the right,
      // and diagnostics/tools in a dedicated bottom tray.
      ImGuiID center = dockspaceID;
      ImGuiID left = 0, right = 0, bottom = 0;
      ImGuiID leftTop = 0, leftBottom = 0;
      ImGui::DockBuilderSplitNode(center, ImGuiDir_Left, 0.205f, &left,
                                  &center);
      ImGui::DockBuilderSplitNode(center, ImGuiDir_Right, 0.255f, &right,
                                  &center);
      ImGui::DockBuilderSplitNode(center, ImGuiDir_Down, 0.235f, &bottom,
                                  &center);
      ImGui::DockBuilderSplitNode(left, ImGuiDir_Down, 0.34f, &leftBottom,
                                  &leftTop);

      ImGui::DockBuilderDockWindow("Hierarchy", leftTop);
      ImGui::DockBuilderDockWindow("Assets", leftBottom);
      ImGui::DockBuilderDockWindow("Inspector", right);
      ImGui::DockBuilderDockWindow("Console", bottom);
      ImGui::DockBuilderDockWindow("Logic Editor", bottom);
      ImGui::DockBuilderDockWindow("C++ Workspace", bottom);
      ImGui::DockBuilderDockWindow("Scene", center);
      ImGui::DockBuilderFinish(dockspaceID);
    } else if (!dockLayoutBuilt) {
      dockLayoutBuilt = true;
    }

    // ----------------------------------------------------
    // Menu
    // ----------------------------------------------------

    if (ImGui::BeginMenuBar()) {
      if (ImGui::BeginMenu("File")) {
        ImGui::MenuItem("New Scene");
        ImGui::MenuItem("Open Scene");
        ImGui::MenuItem("Save Scene");

        ImGui::Separator();

        if (ImGui::MenuItem("Exit")) {
          running = false;
        }

        ImGui::EndMenu();
      }

      if (ImGui::BeginMenu("GameObject")) {
        if (ImGui::MenuItem("Create Cube")) {
          SpawnObject(objects, selectedObject, camera, PrimitiveType::Cube);
        }

        ImGui::EndMenu();
      }

      if (ImGui::BeginMenu("Create Primitive")) {
        const PrimitiveType types[] = {
            PrimitiveType::Cube, PrimitiveType::Sphere, PrimitiveType::Cylinder,
            PrimitiveType::Cone, PrimitiveType::Plane};
        for (PrimitiveType type : types) {
          if (ImGui::MenuItem(PrimitiveName(type))) {
            SpawnObject(objects, selectedObject, camera, type);
          }
        }
        ImGui::Separator();
        if (ImGui::MenuItem("Camera"))
          SpawnCamera(objects, selectedObject, camera);
        ImGui::EndMenu();
      }

      if (ImGui::BeginMenu("Component")) {
        ImGui::MenuItem("Transform");
        ImGui::MenuItem("Mesh Renderer");
        ImGui::MenuItem("Material");
        ImGui::MenuItem("Light");

        ImGui::Separator();

        ImGui::MenuItem("Physics");
        ImGui::MenuItem("Hitbox");
        ImGui::MenuItem("Raycast Target");
        ImGui::MenuItem("Audio Source");

        ImGui::EndMenu();
      }

      if (ImGui::BeginMenu("Terrain")) {
        if (ImGui::MenuItem("Regenerate Infinite World")) {
          gWorldSettings.seed = std::random_device{}();
          gWorldNeedsRebuild = true;
          UpdateInfiniteWorld(camera, true);
        }

        if (ImGui::MenuItem("Regenerate Same Seed")) {
          gWorldNeedsRebuild = true;
          UpdateInfiniteWorld(camera, true);
        }

        ImGui::Separator();
        ImGui::Text("Chunk: %.0f x %.0f m", gWorldSettings.chunkWidth,
                    gWorldSettings.chunkLength);
        ImGui::Text("Visible radius: %d", gWorldSettings.viewDistance);
        ImGui::Text("Chunks loaded: %zu", gWorldChunks.size());
        ImGui::Separator();
        ImGui::Checkbox("Enable Sculpt Brush", &gTerrainBrushEnabled);
        ImGui::TextUnformatted("Sculpt Brush (click/drag on terrain)");
        const char *brushModes[] = {"Raise", "Lower", "Smooth", "Paint"};
        ImGui::Combo("Brush", &gTerrainBrushMode, brushModes, 4);
        ImGui::DragFloat("Brush Radius", &gTerrainBrushRadius, 0.25f, 1.0f,
                         32.0f, "%.1f m");
        ImGui::DragFloat("Brush Strength", &gTerrainBrushStrength, 0.05f, 0.1f,
                         5.0f, "%.2f");
        float paint[3] = {gTerrainBrushColor.r, gTerrainBrushColor.g,
                          gTerrainBrushColor.b};
        if (ImGui::ColorEdit3("Paint Color", paint))
          gTerrainBrushColor = glm::vec3(paint[0], paint[1], paint[2]);
        if (ImGui::Button("Undo Terrain Edit"))
          TerrainUndo();
        ImGui::SameLine();
        if (ImGui::Button("Redo Terrain Edit"))
          TerrainRedo();
        ImGui::Text("Undo steps: %zu", gTerrainUndo.size());

        ImGui::EndMenu();
      }

      if (ImGui::BeginMenu("Window")) {
        ImGui::MenuItem("Hierarchy", nullptr, &showModules);
        ImGui::MenuItem("Asset Browser", nullptr, &showAssets);
        // Legacy duplicate workspace intentionally removed; the unified Scene
        // owns the viewport.
        ImGui::Separator();
        ImGui::MenuItem("Console");

        ImGui::EndMenu();
      }

      ImGui::EndMenuBar();
    }

    // Editor toolbar: creation on the left, transform tools in the middle,
    // and workspace / simulation controls grouped on the right.
    ImGui::BeginChild("EditorToolbar", ImVec2(0.0f, 42.0f), true,
                      ImGuiWindowFlags_NoScrollbar);
    ImGui::TextColored(ImVec4(0.36f, 0.86f, 0.78f, 1.0f), "FOUNDATION");
    ImGui::SameLine();
    ImGui::TextDisabled("/ EDITOR");
    ImGui::SameLine();
    ImGui::SeparatorEx(ImGuiSeparatorFlags_Vertical);
    ImGui::SameLine();
    if (ImGui::Button("+ Create"))
      ImGui::OpenPopup("ToolbarCreatePopup");
    if (ImGui::BeginPopup("ToolbarCreatePopup")) {
      if (ImGui::MenuItem("2D Rectangle")) {
        Sprite sprite;
        sprite.name = "Rectangle " + std::to_string(studio.sprites.size() + 1);
        studio.sprites.push_back(sprite);
        studio.selected2D = static_cast<int>(studio.sprites.size()) - 1;
        studio.activeMode = 0;
      }
      if (ImGui::BeginMenu("3D Primitive")) {
        if (ImGui::MenuItem("Cube")) {
          Object3D o;
          o.name = "Cube " + std::to_string(studio.objects.size() + 1);
          studio.objects.push_back(o);
          studio.selected3D = static_cast<int>(studio.objects.size()) - 1;
          studio.activeMode = 1;
        }
        if (ImGui::MenuItem("Sphere")) {
          Object3D o;
          o.name = "Sphere " + std::to_string(studio.objects.size() + 1);
          o.primitive = PrimitiveType::Sphere;
          studio.objects.push_back(o);
          studio.selected3D = static_cast<int>(studio.objects.size()) - 1;
          studio.activeMode = 1;
        }
        if (ImGui::MenuItem("Cylinder")) {
          Object3D o;
          o.name = "Cylinder " + std::to_string(studio.objects.size() + 1);
          o.primitive = PrimitiveType::Cylinder;
          studio.objects.push_back(o);
          studio.selected3D = static_cast<int>(studio.objects.size()) - 1;
          studio.activeMode = 1;
        }
        if (ImGui::MenuItem("Plane")) {
          Object3D o;
          o.name = "Plane " + std::to_string(studio.objects.size() + 1);
          o.primitive = PrimitiveType::Plane;
          studio.objects.push_back(o);
          studio.selected3D = static_cast<int>(studio.objects.size()) - 1;
          studio.activeMode = 1;
        }
        ImGui::EndMenu();
      }
      ImGui::EndPopup();
    }
    ImGui::SameLine();
    ImGui::SeparatorEx(ImGuiSeparatorFlags_Vertical);
    ImGui::SameLine();
    auto ToolButton = [&](const char *label, GizmoMode mode,
                          const char *tooltip) {
      bool selected = (gGizmo.mode == mode);
      if (selected)
        ImGui::PushStyleColor(ImGuiCol_Button,
                              ImGui::GetStyleColorVec4(ImGuiCol_ButtonActive));
      if (ImGui::Button(label, ImVec2(66.0f, 28.0f))) {
        gGizmo.mode = mode;
        transformMode = static_cast<int>(mode) + 1;
        gAudio.PlayTone(mode == GizmoMode::Move
                            ? 520.0f
                            : (mode == GizmoMode::Rotate ? 660.0f : 790.0f),
                        0.035f, 0.05f);
      }
      if (selected)
        ImGui::PopStyleColor();
      if (ImGui::IsItemHovered())
        ImGui::SetTooltip("%s", tooltip);
    };
    ImGui::BeginDisabled(gPlayMode.playing);
    ToolButton("Move", GizmoMode::Move, "Move the selected object");
    ImGui::SameLine();
    ToolButton("Rotate", GizmoMode::Rotate, "Rotate the selected object");
    ImGui::SameLine();
    ToolButton("Scale", GizmoMode::Scale, "Scale the selected object");
    ImGui::SameLine();
    if (ImGui::Button(gGizmo.localSpace ? "Local" : "World",
                      ImVec2(62.0f, 28.0f)))
      gGizmo.localSpace = !gGizmo.localSpace;
    ImGui::SameLine();
    if (ImGui::Button(gGizmo.snapping ? "Snap: On" : "Snap: Off",
                      ImVec2(78.0f, 28.0f)))
      gGizmo.snapping = !gGizmo.snapping;
    if (ImGui::IsItemHovered())
      ImGui::SetTooltip("Toggle transform snapping. Uses the engine default "
                        "move, rotate and scale increments.");
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::SeparatorEx(ImGuiSeparatorFlags_Vertical);
    ImGui::SameLine();
    if (ImGui::RadioButton("2D", studio.activeMode == 0))
      studio.activeMode = 0;
    ImGui::SameLine();
    if (ImGui::RadioButton("3D", studio.activeMode == 1))
      studio.activeMode = 1;
    ImGui::SameLine();
    ImGui::Checkbox("Blinn-Phong##Toolbar", &studio.useBlinnPhong);
    if (ImGui::IsItemHovered())
      ImGui::SetTooltip("Switch between Phong and Blinn-Phong lighting");
    ImGui::SameLine();
    if (gPlayMode.playing) {
      ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.55f, 0.16f, 0.12f, 1.0f));
      if (ImGui::Button("STOP", ImVec2(76.0f, 28.0f))) {
        ExitPlayMode(objects, studio);
        logic.ResetPlayState();
        gAudio.PlayTone(260.0f, 0.08f, 0.06f);
      }
      ImGui::PopStyleColor();
      ImGui::SameLine();
      ImGui::TextColored(ImVec4(1.0f, 0.55f, 0.42f, 1.0f),
                         "PLAYING  |  Shift+Q to stop");
    } else {
      ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.16f, 0.55f, 0.20f, 1.0f));
      if (ImGui::Button("PLAY", ImVec2(76.0f, 28.0f))) {
        EnterPlayMode(objects, studio);
        logic.ResetPlayState();
        gAudio.PlayTone(880.0f, 0.08f, 0.06f);
      }
      ImGui::PopStyleColor();
      ImGui::SameLine();
      ImGui::TextDisabled("EDITOR");
    }
    ImGui::EndChild();

    // ----------------------------------------------------
    // Dockspace
    // ----------------------------------------------------

    ImGui::DockSpace(dockspaceID, ImVec2(0, 0),
                     ImGuiDockNodeFlags_PassthruCentralNode);

    ImGui::End();

    // ----------------------------------------------------
    // Hierarchy
    // ----------------------------------------------------

    if (showLegacyPanels) {
      ImGui::Begin("Legacy Hierarchy", &showLegacyPanels);

      ImGui::TextUnformatted("SCENE");

      ImGui::Separator();

      if (ImGui::TreeNode("Scene")) {
        for (int i = 0; i < static_cast<int>(objects.size()); ++i) {
          ImGuiTreeNodeFlags flags =
              ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;

          if (i == selectedObject) {
            flags |= ImGuiTreeNodeFlags_Selected;
          }

          std::string hierarchyLabel =
              objects[i].isCamera ? (std::string("Camera ") + objects[i].name)
                                  : objects[i].name;
          if (ImGui::TreeNodeEx(hierarchyLabel.c_str(), flags)) {
            if (ImGui::IsItemClicked()) {
              selectedObject = i;
              for (int j = 0; j < static_cast<int>(objects.size()); ++j)
                objects[j].selected = (j == selectedObject);
              gAudio.PlayTone(580.0f, 0.035f, 0.045f);
            }
          }
        }

        ImGui::TreePop();
      }

      ImGui::Separator();

      ImGui::TextUnformatted("Shapes");
      ImGui::SameLine(ImGui::GetContentRegionAvail().x - 28.0f);
      if (ImGui::SmallButton("+"))
        ImGui::OpenPopup("ShapesPlus");

      if (ImGui::BeginPopup("ShapesPlus")) {
        const PrimitiveType types[] = {
            PrimitiveType::Cube, PrimitiveType::Sphere, PrimitiveType::Cylinder,
            PrimitiveType::Cone, PrimitiveType::Plane};
        for (PrimitiveType type : types) {
          if (ImGui::MenuItem(PrimitiveName(type)))
            SpawnObject(objects, selectedObject, camera, type);
        }
        ImGui::Separator();
        if (ImGui::MenuItem("Camera"))
          SpawnCamera(objects, selectedObject, camera);
        ImGui::Separator();
        if (ImGui::MenuItem("Directional Light"))
          SpawnLight(objects, selectedObject, camera,
                     SceneLightType::Directional);
        if (ImGui::MenuItem("Point Light"))
          SpawnLight(objects, selectedObject, camera, SceneLightType::Point);
        if (ImGui::MenuItem("Spot Light"))
          SpawnLight(objects, selectedObject, camera, SceneLightType::Spot);
        ImGui::EndPopup();
      }

      if (ImGui::Button("Cube"))
        SpawnObject(objects, selectedObject, camera, PrimitiveType::Cube);
      ImGui::SameLine();
      if (ImGui::Button("Sphere"))
        SpawnObject(objects, selectedObject, camera, PrimitiveType::Sphere);
      if (ImGui::Button("Cylinder"))
        SpawnObject(objects, selectedObject, camera, PrimitiveType::Cylinder);
      ImGui::SameLine();
      if (ImGui::Button("Cone"))
        SpawnObject(objects, selectedObject, camera, PrimitiveType::Cone);
      if (ImGui::Button("Plane"))
        SpawnObject(objects, selectedObject, camera, PrimitiveType::Plane);
      ImGui::SameLine();
      if (ImGui::Button("Camera"))
        SpawnCamera(objects, selectedObject, camera);
      ImGui::SameLine();
      if (ImGui::Button("+ Light"))
        SpawnLight(objects, selectedObject, camera, SceneLightType::Point);

      if (ImGui::Button("Generate World")) {
        gWorldNeedsRebuild = true;
        UpdateInfiniteWorld(camera, true);
      }

      ImGui::End();

      // ----------------------------------------------------
      // 2D Physics panel
      // ----------------------------------------------------
      ImGui::Begin("Physics Sandbox (Legacy)");
      ImGui::TextUnformatted("Standalone 2D rigid-body sandbox");
      ImGui::Separator();
      ImGui::Checkbox("Playing", &gPhysics2DPlaying);
      ImGui::DragFloat("Gravity", &gPhysics2DGravity, 0.1f, -100.0f, 100.0f);
      ImGui::SliderInt("Solver Iterations", &gPhysics2DSolverIterations, 1, 32);

      if (ImGui::Button("Reset 2D World"))
        ResetPhysics2DWorld();
      ImGui::SameLine();
      if (ImGui::Button("Add Box")) {
        PhysicsObject2D box = MakePhysics2DBox(
            (std::string("2D Box ") + std::to_string(gPhysics2D.size()))
                .c_str(),
            {0.0f, 3.5f}, {0.65f, 0.65f});
        gPhysics2D.push_back(box);
        gPhysics2DSelected = static_cast<int>(gPhysics2D.size()) - 1;
      }
      if (ImGui::Button("Add Ball")) {
        PhysicsObject2D ball = MakePhysics2DCircle(
            (std::string("2D Ball ") + std::to_string(gPhysics2D.size()))
                .c_str(),
            {2.0f, 4.0f}, 0.55f);
        gPhysics2D.push_back(ball);
        gPhysics2DSelected = static_cast<int>(gPhysics2D.size()) - 1;
      }

      if (gPhysics2DSelected >= 0 &&
          gPhysics2DSelected < static_cast<int>(gPhysics2D.size())) {
        PhysicsObject2D &p2 = gPhysics2D[gPhysics2DSelected];
        ImGui::Separator();
        ImGui::Text("%s", p2.name.c_str());
        ImGui::Checkbox("Enabled", &p2.body.enabled);
        ImGui::Checkbox("Kinematic", &p2.body.isKinematic);
        ImGui::Checkbox("Gravity", &p2.body.useGravity);
        ImGui::Checkbox("Trigger", &p2.body.isTrigger);
        ImGui::SliderFloat("Restitution", &p2.body.restitution, 0.0f, 1.0f);
        ImGui::SliderFloat("Friction", &p2.body.friction, 0.0f, 1.0f);
        ImGui::DragFloat("Gravity Scale", &p2.body.gravityScale, 0.05f, -10.0f,
                         10.0f);
        ImGui::DragFloat("Linear Damping", &p2.body.linearDamping, 0.01f, 0.0f,
                         20.0f);
        ImGui::DragFloat2("Position", glm::value_ptr(p2.body.position), 0.05f);
        ImGui::DragFloat2("Velocity", glm::value_ptr(p2.body.velocity), 0.05f);
        if (p2.body.shape == PhysicsShape2D::Box) {
          if (ImGui::DragFloat2("Half Extents",
                                glm::value_ptr(p2.body.halfExtents), 0.05f,
                                0.05f, 20.0f))
            RefreshPhysics2DMass(p2.body);
        } else {
          if (ImGui::DragFloat("Radius", &p2.body.radius, 0.05f, 0.05f, 20.0f))
            RefreshPhysics2DMass(p2.body);
        }
        if (ImGui::Button("Apply Upward Impulse"))
          p2.body.velocity.y += 6.0f;
      }
      ImGui::Separator();
      ImGui::Text("Bodies: %d", static_cast<int>(gPhysics2D.size()));
      ImGui::Text("Fixed step: 120 Hz");
      ImGui::End();

      // ----------------------------------------------------
      // Inspector
      // ----------------------------------------------------

      ImGui::Begin("Legacy Inspector", &showLegacyPanels);
      ImGui::BeginDisabled(gPlayMode.playing);

      if (selectedObject >= 0 &&
          selectedObject < static_cast<int>(objects.size())) {
        SceneObject &object = objects[selectedObject];

        ImGui::Text("%s", object.name.c_str());
        if (object.isCamera)
          ImGui::SameLine(), ImGui::TextDisabled("Camera");

        ImGui::Separator();

        if (ImGui::Button("+ Add Component", ImVec2(-1.0f, 28.0f)))
          ImGui::OpenPopup("InspectorAddComponent");

        if (ImGui::BeginPopup("InspectorAddComponent")) {
          ImGui::TextUnformatted("Add Component");
          ImGui::Separator();

          if (ImGui::Selectable("Transform", false))
            object.components.transform = true;
          if (ImGui::Selectable("Mesh Renderer", false))
            object.components.meshRenderer = true;
          if (ImGui::Selectable("Material", false))
            object.components.material = true;
          if (ImGui::Selectable("Light", false))
            object.components.light = true;
          if (ImGui::Selectable("Physics / Rigidbody", false)) {
            object.components.physics = true;
            object.components.hitbox = true;
            RefreshAutoPhysics(object);
          }
          if (ImGui::Selectable("Hitbox", false)) {
            object.components.hitbox = true;
            object.body.autoHitbox = true;
            RefreshAutoPhysics(object);
          }
          if (ImGui::Selectable("Raycast Target", false))
            object.components.raycastTarget = true;
          if (ImGui::Selectable("Audio Source", false))
            object.components.audioSource = true;
          if (ImGui::Selectable("Camera", false)) {
            object.isCamera = true;
            object.components.meshRenderer = false;
          }

          ImGui::EndPopup();
        }

        ImGui::Separator();

        const char *primitiveNames[] = {"Cube", "Sphere", "Cylinder",
                                        "Cone", "Plane",  "Terrain"};
        int primitiveIndex = static_cast<int>(object.primitive);
        if (ImGui::Combo("Primitive", &primitiveIndex, primitiveNames, 6))
          object.primitive = static_cast<PrimitiveType>(primitiveIndex);

        ImGui::Checkbox("Visible", &object.visible);

        if (ImGui::CollapsingHeader("Transform",
                                    ImGuiTreeNodeFlags_DefaultOpen)) {
          if (DrawUnityTransform(object)) {
            CaptureHierarchyLocalTransform(objects, selectedObject);
            object.body.velocity = glm::vec3(0.0f);
            object.body.grounded = false;
            RefreshAutoPhysics(object);
          }
        }

        if (ImGui::CollapsingHeader("Parent / Child",
                                    ImGuiTreeNodeFlags_DefaultOpen)) {
          const char *parentLabel = object.parentName.empty()
                                        ? "No parent (root)"
                                        : object.parentName.c_str();
          if (ImGui::BeginCombo("Parent object", parentLabel)) {
            if (ImGui::Selectable("No parent (root)",
                                  object.parentName.empty())) {
              object.parentName.clear();
              object.hierarchyLocalInitialized = false;
            }
            for (int parentIndex = 0;
                 parentIndex < static_cast<int>(objects.size());
                 ++parentIndex) {
              if (parentIndex == selectedObject ||
                  WouldCreateHierarchyCycle(objects, selectedObject,
                                            parentIndex))
                continue;
              const std::string &candidateName = objects[parentIndex].name;
              if (ImGui::Selectable(candidateName.c_str(),
                                    object.parentName == candidateName)) {
                object.parentName = candidateName;
                object.hierarchyLocalInitialized = false;
                CaptureHierarchyLocalTransform(objects, selectedObject);
              }
            }
            ImGui::EndCombo();
          }
          if (!object.parentName.empty()) {
            ImGui::TextDisabled("Child of: %s", object.parentName.c_str());
            if (ImGui::Button("Unparent")) {
              object.parentName.clear();
              object.hierarchyLocalInitialized = false;
            }
          } else
            ImGui::TextDisabled(
                "Root object. Assign a parent to make this a child.");
        }

        if (object.primitive == PrimitiveType::Terrain) {
          if (ImGui::CollapsingHeader("Infinite World",
                                      ImGuiTreeNodeFlags_DefaultOpen)) {
            bool oldEnabled = gWorldSettings.enabled;
            int oldResolution = gWorldSettings.chunkResolution;
            float oldChunkWidth = gWorldSettings.chunkWidth;
            float oldChunkLength = gWorldSettings.chunkLength;
            float oldMinimumHeight = gWorldSettings.minimumHeight;
            float oldMaximumHeight = gWorldSettings.maximumHeight;
            int oldViewDistance = gWorldSettings.viewDistance;
            float oldHeightRange = gWorldSettings.heightRange;
            float oldPointSpacing = gWorldSettings.pointSpacing;
            float oldStartingHeight = gWorldSettings.startingHeight;
            float oldTransition = gWorldSettings.biomeTransition;

            ImGui::Checkbox("Enabled", &gWorldSettings.enabled);

            ImGui::DragFloat("Chunk Width (X)", &gWorldSettings.chunkWidth,
                             0.25f, 8.0f, 256.0f);
            ImGui::DragFloat("Chunk Length (Z)", &gWorldSettings.chunkLength,
                             0.25f, 8.0f, 256.0f);
            ImGui::DragInt("Chunk Resolution", &gWorldSettings.chunkResolution,
                           1.0f, 9, 129);
            ImGui::DragInt("View Distance", &gWorldSettings.viewDistance, 1.0f,
                           1, 12);
            ImGui::DragFloat("Minimum Height", &gWorldSettings.minimumHeight,
                             0.1f, -1000.0f, 1000.0f);
            ImGui::DragFloat("Maximum Height", &gWorldSettings.maximumHeight,
                             0.1f, -1000.0f, 1000.0f);
            ImGui::DragFloat("Algorithm Point Spacing",
                             &gWorldSettings.pointSpacing, 0.05f, 0.05f, 16.0f,
                             "%.2f");
            ImGui::DragFloat("Random Range", &gWorldSettings.heightRange, 0.1f,
                             0.0f, 100.0f, "%.1f");
            ImGui::DragFloat("Biome Transition",
                             &gWorldSettings.biomeTransition, 0.01f, 0.01f,
                             2.0f);

            ImGui::InputScalar("Seed", ImGuiDataType_U32, &gWorldSettings.seed);

            if (oldEnabled != gWorldSettings.enabled ||
                oldResolution != gWorldSettings.chunkResolution ||
                std::abs(oldChunkWidth - gWorldSettings.chunkWidth) > 0.0001f ||
                std::abs(oldChunkLength - gWorldSettings.chunkLength) >
                    0.0001f ||
                std::abs(oldMinimumHeight - gWorldSettings.minimumHeight) >
                    0.0001f ||
                std::abs(oldMaximumHeight - gWorldSettings.maximumHeight) >
                    0.0001f ||
                oldViewDistance != gWorldSettings.viewDistance ||
                std::abs(oldHeightRange - gWorldSettings.heightRange) >
                    0.0001f ||
                std::abs(oldPointSpacing - gWorldSettings.pointSpacing) >
                    0.0001f ||
                std::abs(oldStartingHeight - gWorldSettings.startingHeight) >
                    0.0001f ||
                std::abs(oldTransition - gWorldSettings.biomeTransition) >
                    0.0001f) {
              gWorldSettings.chunkWidth =
                  std::clamp(gWorldSettings.chunkWidth, 8.0f, 256.0f);
              gWorldSettings.chunkLength =
                  std::clamp(gWorldSettings.chunkLength, 8.0f, 256.0f);
              if (gWorldSettings.maximumHeight < gWorldSettings.minimumHeight)
                std::swap(gWorldSettings.maximumHeight,
                          gWorldSettings.minimumHeight);
              gWorldSettings.startingHeight = (gWorldSettings.minimumHeight +
                                               gWorldSettings.maximumHeight) *
                                              0.5f;
              gWorldSettings.chunkResolution =
                  std::clamp(gWorldSettings.chunkResolution, 9, 129);
              if ((gWorldSettings.chunkResolution % 2) == 0)
                ++gWorldSettings.chunkResolution;
              gWorldSettings.viewDistance =
                  std::clamp(gWorldSettings.viewDistance, 1, 12);
              gWorldSettings.heightRange =
                  std::max(0.0f, gWorldSettings.heightRange);
              gWorldSettings.pointSpacing =
                  std::clamp(gWorldSettings.pointSpacing, 0.05f, 16.0f);
              gWorldSettings.biomeTransition =
                  std::clamp(gWorldSettings.biomeTransition, 0.01f, 2.0f);
              gWorldNeedsRebuild = true;
            }

            if (ImGui::Button("New World Seed")) {
              gWorldSettings.seed = std::random_device{}();
              gWorldNeedsRebuild = true;
            }

            ImGui::SameLine();

            if (ImGui::Button("Regenerate World")) {
              gWorldNeedsRebuild = true;
              UpdateInfiniteWorld(camera, true);
            }
          }

          if (ImGui::CollapsingHeader("Biomes",
                                      ImGuiTreeNodeFlags_DefaultOpen)) {
            for (BiomeDefinition &biome : gBiomes) {
              if (!ImGui::TreeNode(biome.name.c_str()))
                continue;

              bool changed = false;
              changed |= ImGui::ColorEdit3("Color Min",
                                           glm::value_ptr(biome.colorMin));
              changed |= ImGui::ColorEdit3("Color Max",
                                           glm::value_ptr(biome.colorMax));
              changed |= ImGui::DragFloatRange2(
                  "Biome Size", &biome.sizeMin, &biome.sizeMax, 1.0f, 8.0f,
                  1000.0f, "Min %.0f", "Max %.0f");
              changed |= ImGui::DragFloatRange2(
                  "Object Spacing", &biome.objectMinDistance,
                  &biome.objectMaxDistance, 0.25f, 0.5f, 100.0f, "Min %.1f",
                  "Max %.1f");
              changed |= ImGui::DragIntRange2(
                  "Objects per chunk", &biome.minObjectsPerChunk,
                  &biome.maxObjectsPerChunk, 1.0f, 0, 48, "Min %d", "Max %d");
              char spawnable[256], blocked[256];
              std::snprintf(spawnable, sizeof(spawnable), "%s",
                            biome.spawnableObjectTypes.c_str());
              std::snprintf(blocked, sizeof(blocked), "%s",
                            biome.nonSpawnableObjectTypes.c_str());
              if (ImGui::InputText("Spawnable types (comma separated)",
                                   spawnable, sizeof(spawnable))) {
                biome.spawnableObjectTypes = spawnable;
                changed = true;
              }
              if (ImGui::InputText("Blocked types (comma separated)", blocked,
                                   sizeof(blocked))) {
                biome.nonSpawnableObjectTypes = blocked;
                changed = true;
              }

              biome.minObjectsPerChunk =
                  std::clamp(biome.minObjectsPerChunk, 0, 48);
              biome.maxObjectsPerChunk = std::clamp(
                  biome.maxObjectsPerChunk, biome.minObjectsPerChunk, 48);
              biome.sizeMin = std::max(8.0f, biome.sizeMin);
              biome.sizeMax = std::max(biome.sizeMin + 1.0f, biome.sizeMax);
              biome.objectMinDistance = std::max(0.5f, biome.objectMinDistance);
              biome.objectMaxDistance = std::max(biome.objectMinDistance + 0.1f,
                                                 biome.objectMaxDistance);

              if (changed)
                gWorldNeedsRebuild = true;

              ImGui::TreePop();
            }
          }
        }

        if (object.components.light &&
            ImGui::CollapsingHeader("Light", ImGuiTreeNodeFlags_DefaultOpen)) {
          ImGui::Checkbox("Light enabled", &object.light.enabled);
          const char *lightTypes[] = {"Directional", "Point", "Spot"};
          int lightType = static_cast<int>(object.light.type);
          if (ImGui::Combo("Light type", &lightType, lightTypes,
                           IM_ARRAYSIZE(lightTypes)))
            object.light.type = static_cast<SceneLightType>(lightType);
          ImGui::ColorEdit3("Light color", glm::value_ptr(object.light.color));
          ImGui::DragFloat("Intensity", &object.light.intensity, 0.25f, 0.0f,
                           500.0f);
          if (object.light.type != SceneLightType::Directional)
            ImGui::DragFloat("Range", &object.light.range, 0.25f, 0.5f,
                             1000.0f);
          if (object.light.type == SceneLightType::Directional ||
              object.light.type == SceneLightType::Spot)
            ImGui::DragFloat3("Direction",
                              glm::value_ptr(object.light.direction), 0.02f,
                              -1.0f, 1.0f);
          if (object.light.type == SceneLightType::Spot) {
            ImGui::DragFloat("Inner cone", &object.light.innerAngle, 0.5f, 1.0f,
                             89.0f);
            ImGui::DragFloat("Outer cone", &object.light.outerAngle, 0.5f,
                             object.light.innerAngle, 89.9f);
            object.light.outerAngle =
                std::max(object.light.innerAngle, object.light.outerAngle);
          }
        }

        if (object.isCamera &&
            ImGui::CollapsingHeader("Camera", ImGuiTreeNodeFlags_DefaultOpen)) {
          ImGui::Checkbox("Enabled", &object.camera.enabled);
          ImGui::SliderFloat("Field of View", &object.camera.fieldOfView, 20.0f,
                             120.0f, "%.1f deg");
          ImGui::DragFloat("Near Clip", &object.camera.nearClip, 0.01f, 0.001f,
                           100.0f);
          ImGui::DragFloat("Far Clip", &object.camera.farClip, 1.0f, 10.0f,
                           100000.0f);
          const char *controllerNames[] = {"Manual", "First Person",
                                           "Third Person", "Cinematic"};
          int controller = static_cast<int>(object.camera.controller);
          if (ImGui::Combo("Controller", &controller, controllerNames,
                           IM_ARRAYSIZE(controllerNames))) {
            object.camera.controller =
                static_cast<CameraControllerType>(controller);
            object.camera.cinematicTime = 0.0f;
          }
          if (object.camera.controller != CameraControllerType::Manual) {
            static char cameraTargetSearch[96] = {};
            ImGui::InputTextWithHint("Target search", "Filter scene objects...",
                                     cameraTargetSearch,
                                     sizeof(cameraTargetSearch));
            const char *targetLabel = object.camera.targetObject.empty()
                                          ? "Select target..."
                                          : object.camera.targetObject.c_str();
            if (ImGui::BeginCombo("Target object", targetLabel)) {
              const std::string filter = cameraTargetSearch;
              for (const SceneObject &candidate : objects) {
                if (&candidate == &object || candidate.isCamera ||
                    candidate.primitive == PrimitiveType::Terrain)
                  continue;
                if (!filter.empty() &&
                    candidate.name.find(filter) == std::string::npos)
                  continue;
                if (ImGui::Selectable(candidate.name.c_str(),
                                      object.camera.targetObject ==
                                          candidate.name))
                  object.camera.targetObject = candidate.name;
              }
              ImGui::EndCombo();
            }
            ImGui::DragFloat("Mouse sensitivity",
                             &object.camera.mouseSensitivity, 0.005f, 0.01f,
                             1.0f, "%.3f");
            ImGui::Checkbox("Look at target", &object.camera.lookAtTarget);
            if (object.camera.controller == CameraControllerType::FirstPerson)
              ImGui::DragFloat("Eye height", &object.camera.lookHeight, 0.05f,
                               -2.0f, 8.0f);
            if (object.camera.controller == CameraControllerType::ThirdPerson) {
              ImGui::DragFloat("Follow distance", &object.camera.followDistance,
                               0.1f, 1.0f, 50.0f);
              ImGui::DragFloat("Follow height", &object.camera.followHeight,
                               0.1f, -5.0f, 30.0f);
              ImGui::DragFloat("Look height", &object.camera.lookHeight, 0.1f,
                               -5.0f, 10.0f);
              ImGui::DragFloat("Smoothing", &object.camera.smoothing, 0.1f,
                               0.1f, 30.0f);
              ImGui::DragFloat("Orbit yaw", &object.camera.orbitYaw, 0.5f,
                               -360.0f, 360.0f);
              ImGui::DragFloat("Orbit pitch", &object.camera.orbitPitch, 0.5f,
                               -75.0f, 75.0f);
            }
            if (object.camera.controller == CameraControllerType::Cinematic) {
              ImGui::DragFloat3("Path start",
                                glm::value_ptr(object.camera.cinematicStart),
                                0.1f);
              ImGui::DragFloat3(
                  "Path end", glm::value_ptr(object.camera.cinematicEnd), 0.1f);
              ImGui::DragFloat("Path duration",
                               &object.camera.cinematicDuration, 0.1f, 0.1f,
                               300.0f);
              if (ImGui::Button("Restart camera path"))
                object.camera.cinematicTime = 0.0f;
            }
          }
          if (ImGui::Button("Set As Active Play Camera"))
            gPlayMode.activeCameraObject = selectedObject;
          if (gPlayMode.playing &&
              gPlayMode.activeCameraObject == selectedObject) {
            ImGui::SameLine();
            ImGui::TextDisabled("ACTIVE");
          }

          ImGui::Separator();
          ImGui::TextUnformatted("Play Camera");
          int activeCamera = gPlayMode.activeCameraObject;
          const char *activeName = "None";
          if (activeCamera >= 0 &&
              activeCamera < static_cast<int>(objects.size()) &&
              objects[activeCamera].isCamera)
            activeName = objects[activeCamera].name.c_str();

          if (ImGui::BeginCombo("##ActivePlayCamera", activeName)) {
            for (int cameraIndex = 0;
                 cameraIndex < static_cast<int>(objects.size());
                 ++cameraIndex) {
              if (!objects[cameraIndex].isCamera)
                continue;
              const bool selectedCamera =
                  (cameraIndex == gPlayMode.activeCameraObject);
              if (ImGui::Selectable(objects[cameraIndex].name.c_str(),
                                    selectedCamera))
                gPlayMode.activeCameraObject = cameraIndex;
              if (selectedCamera)
                ImGui::SetItemDefaultFocus();
            }
            ImGui::EndCombo();
          }
        }

        if (ImGui::CollapsingHeader("Components",
                                    ImGuiTreeNodeFlags_DefaultOpen)) {
          ImGui::Checkbox("Mesh Renderer", &object.components.meshRenderer);

          ImGui::Checkbox("Material", &object.components.material);

          ImGui::Checkbox("Light", &object.components.light);

          if (ImGui::Checkbox("Physics", &object.components.physics)) {
            if (object.components.physics && object.body.autoHitbox)
              object.components.hitbox = true;
            if (!object.components.physics) {
              object.body.velocity = glm::vec3(0.0f);
              object.body.force = glm::vec3(0.0f);
              object.body.grounded = false;
            }
            RefreshAutoPhysics(object);
          }

          ImGui::Checkbox("Vertex Hitbox", &object.components.hitbox);

          ImGui::Checkbox("Raycast Target", &object.components.raycastTarget);

          ImGui::Checkbox("Audio Source", &object.components.audioSource);
        }

        if (ImGui::CollapsingHeader("Physics",
                                    ImGuiTreeNodeFlags_DefaultOpen)) {
          ImGui::TextUnformatted(object.components.physics
                                     ? "Rigidbody active"
                                     : "Rigidbody disabled");
          ImGui::DragFloat("World Gravity", &gPhysics3DGravity, 0.05f, 0.0f,
                           100.0f, "%.2f m/s^2");
          ImGui::SameLine();
          if (ImGui::SmallButton("Reset##WorldGravity"))
            gPhysics3DGravity = 9.81f;
          ImGui::Separator();

          if (ImGui::Checkbox("Auto Hitbox", &object.body.autoHitbox)) {
            if (object.body.autoHitbox)
              object.components.hitbox = true;
            RefreshAutoPhysics(object);
          }
          if (ImGui::Checkbox("Auto Weight", &object.body.autoWeight))
            RefreshAutoPhysics(object);
          ImGui::Checkbox("Use Gravity", &object.body.useGravity);
          ImGui::Checkbox("Kinematic", &object.body.isKinematic);

          if (object.body.autoHitbox) {
            RefreshAutoPhysics(object);
            ImGui::TextDisabled(
                "Auto collider: transformed mesh vertices (GJK/EPA)");
            if (object.primitive == PrimitiveType::Plane)
              ImGui::TextDisabled(
                  "Plane: thin solid box; terrain: heightfield");
          } else
            ImGui::TextDisabled("Manual collider: transform-aware box");

          ImGui::DragFloat("Density", &object.body.density, 0.05f, 0.01f,
                           100.0f, "%.2f");
          ImGui::BeginDisabled(object.body.autoWeight);
          ImGui::DragFloat("Mass", &object.body.mass, 0.05f, 0.01f, 100000.0f,
                           "%.2f kg");
          ImGui::EndDisabled();
          ImGui::SliderFloat("Restitution", &object.body.bounce, 0.0f, 1.0f,
                             "%.2f");
          ImGui::SliderFloat("Friction", &object.body.friction, 0.0f, 1.0f,
                             "%.2f");
          ImGui::DragFloat("Gravity Scale", &object.body.gravityScale, 0.05f,
                           0.0f, 10.0f, "%.2f");
          ImGui::DragFloat("Linear Damping", &object.body.linearDamping, 0.01f,
                           0.0f, 20.0f, "%.2f");

          ImGui::Separator();
          ImGui::DragFloat3("Velocity", glm::value_ptr(object.body.velocity),
                            0.05f, -500.0f, 500.0f);
          ImGui::Text("Grounded: %s", object.body.grounded ? "Yes" : "No");
          ImGui::Text("Local bounds  [%.2f %.2f %.2f] -> [%.2f %.2f %.2f]",
                      object.body.hitboxMin.x, object.body.hitboxMin.y,
                      object.body.hitboxMin.z, object.body.hitboxMax.x,
                      object.body.hitboxMax.y, object.body.hitboxMax.z);

          static glm::vec3 forceInput(0.0f);
          ImGui::DragFloat3("Force input", glm::value_ptr(forceInput), 0.1f,
                            -10000.0f, 10000.0f);
          ImGui::BeginDisabled(!object.components.physics ||
                               object.body.isKinematic);
          if (ImGui::Button("Add Force"))
            object.body.force += forceInput;
          ImGui::SameLine();
          if (ImGui::Button("Add Impulse"))
            ApplyImpulse(object, forceInput);
          ImGui::EndDisabled();

          if (ImGui::Button("Reset Velocity")) {
            object.body.velocity = glm::vec3(0.0f);
            object.body.force = glm::vec3(0.0f);
            object.body.grounded = false;
          }
          ImGui::SameLine();
          if (ImGui::Button("Jump")) {
            object.components.physics = true;
            object.components.hitbox = true;
            object.body.grounded = false;
            object.body.velocity.y = 7.0f;
            RefreshAutoPhysics(object);
          }
          ImGui::SameLine();
          if (ImGui::Button("Bounce Test")) {
            object.components.physics = true;
            object.components.hitbox = true;
            object.body.grounded = false;
            object.body.velocity.y = 7.0f;
            RefreshAutoPhysics(object);
          }
        }

        if (ImGui::CollapsingHeader("Material")) {
          float color[3] = {object.color.r, object.color.g, object.color.b};

          if (ImGui::ColorEdit3("Color", color)) {
            object.color = glm::vec3(color[0], color[1], color[2]);
          }
          ImGui::SeparatorText("PBR Material");
          ImGui::SliderFloat("Metallic", &object.metallic, 0.0f, 1.0f, "%.2f");
          ImGui::SliderFloat("Roughness", &object.roughness, 0.045f, 1.0f,
                             "%.2f");
          ImGui::SliderFloat("Ambient Occlusion", &object.ambientOcclusion,
                             0.0f, 1.0f, "%.2f");
        }

        if (ImGui::CollapsingHeader("Audio", ImGuiTreeNodeFlags_DefaultOpen)) {
          ImGui::SliderFloat("Master Volume", &gAudio.masterVolume, 0.0f, 1.0f,
                             "%.2f");
          ImGui::Checkbox("Audio Enabled", &gAudio.enabled);
          if (ImGui::Button("Test Sound"))
            gAudio.PlayTone(740.0f, 0.10f, 0.10f);
        }

      } else {
        ImGui::TextUnformatted("Nothing selected.");
      }

      ImGui::EndDisabled();
      ImGui::End();

      // ----------------------------------------------------
      // Search / Component browser
      // ----------------------------------------------------

      ImGui::Begin("Add Component");

      static char search[128] = "";

      ImGui::InputText("Search", search, sizeof(search));

      ImGui::Separator();

      std::string filter(search);

      auto Matches = [&](const char *name) {
        if (filter.empty())
          return true;

        std::string a(name);
        std::string b(filter);

        std::transform(a.begin(), a.end(), a.begin(), [](unsigned char c) {
          return static_cast<char>(std::tolower(c));
        });

        std::transform(b.begin(), b.end(), b.begin(), [](unsigned char c) {
          return static_cast<char>(std::tolower(c));
        });

        return a.find(b) != std::string::npos;
      };

      if (selectedObject >= 0 &&
          selectedObject < static_cast<int>(objects.size())) {
        SceneObject &selected = objects[selectedObject];

        if (Matches("Transform") && ImGui::Selectable("Transform"))
          selected.components.transform = true;
        if (Matches("Mesh Renderer") && ImGui::Selectable("Mesh Renderer"))
          selected.components.meshRenderer = true;
        if (Matches("Material") && ImGui::Selectable("Material"))
          selected.components.material = true;
        if (Matches("Phong Lighting") && ImGui::Selectable("Phong Lighting"))
          selected.components.light = true;
        if (Matches("Physics") && ImGui::Selectable("Physics")) {
          selected.components.physics = true;
          selected.components.hitbox = true;
          RefreshAutoPhysics(selected);
        }
        if (Matches("Vertex Hitbox") && ImGui::Selectable("Vertex Hitbox")) {
          selected.components.hitbox = true;
          selected.body.autoHitbox = true;
          RefreshAutoPhysics(selected);
        }
        if (Matches("Procedural Terrain") &&
            ImGui::Selectable("Procedural Terrain"))
          selected.primitive = PrimitiveType::Terrain;
        if (Matches("RigidBody") && ImGui::Selectable("RigidBody")) {
          selected.components.physics = true;
          RefreshAutoPhysics(selected);
        }
        if (Matches("Audio Source") && ImGui::Selectable("Audio Source"))
          selected.components.audioSource = true;
        if (Matches("Camera") && ImGui::Selectable("Camera")) {
          selected.isCamera = true;
          selected.components.meshRenderer = false;
        }
      }

      ImGui::End();

      // ----------------------------------------------------
      // Console
      // ----------------------------------------------------

      ImGui::Begin("Console");

      ImGui::TextUnformatted("Engine initialized.");

      ImGui::Text("Editor Objects: %zu", objects.size());

      ImGui::Text("World Chunks: %zu", gWorldChunks.size());

      ImGui::Text("World Cubes: %zu", gWorldObjects.size());

      ImGui::Text("OpenGL: %s",
                  reinterpret_cast<const char *>(glGetString(GL_VERSION)));
      ImGui::Text("Audio: %s", gAudio.stream ? "Ready" : "Unavailable");
      ImGui::Text("Imported models: %zu", studio.objects.size());
      ImGui::Text("2D canvas sprites: %zu", studio.sprites.size());
      ImGui::SeparatorText("Logic / Module Messages");
      const size_t messageStart =
          studio.messages.size() > 18 ? studio.messages.size() - 18 : 0;
      for (size_t messageIndex = messageStart;
           messageIndex < studio.messages.size(); ++messageIndex)
        ImGui::TextWrapped("%s", studio.messages[messageIndex].c_str());
      ImGui::Checkbox("Blinn-Phong Lighting (otherwise Phong)",
                      &studio.useBlinnPhong);
      if (ImGui::CollapsingHeader("3D Lighting Controls",
                                  ImGuiTreeNodeFlags_DefaultOpen)) {
        LightingSettings &l = studio.lighting;
        ImGui::DragFloat3("Sun Direction", glm::value_ptr(l.sunDirection),
                          0.03f, -5.0f, 5.0f);
        ImGui::ColorEdit3("Sun Color", glm::value_ptr(l.sunColor));
        ImGui::SliderFloat("Sun Intensity", &l.sunStrength, 0.0f, 5.0f);
        ImGui::DragFloat3("Point Position", glm::value_ptr(l.pointPosition),
                          0.1f);
        ImGui::ColorEdit3("Point Color", glm::value_ptr(l.pointColor));
        ImGui::SliderFloat("Point Intensity", &l.pointStrength, 0.0f, 180.0f);
        ImGui::SliderFloat("Ambient", &l.ambientStrength, 0.0f, 1.0f);
        ImGui::SliderFloat("Specular", &l.specularStrength, 0.0f, 2.0f);
        ImGui::SliderFloat("Shininess", &l.shininess, 2.0f, 256.0f);
        ImGui::SliderFloat("Exposure", &l.exposure, 0.1f, 4.0f);
        ImGui::SliderFloat("Gamma", &l.gamma, 1.0f, 3.0f);
      }
      ImGui::Text(
          "Gizmo: %s",
          gGizmo.mode == GizmoMode::Move
              ? "Move"
              : (gGizmo.mode == GizmoMode::Rotate ? "Rotate" : "Scale"));

      ImGui::End();

      // ----------------------------------------------------
    } // Legacy duplicate editor UI (disabled by default).

    // Shared editor panels. Both object types remain visible together.
    // Selecting an item switches the active Scene viewport and Inspector.
    // ----------------------------------------------------
    if (showModules) {
      ImGui::Begin("Hierarchy", &showModules);
      ImGui::TextColored(ImVec4(0.36f, 0.86f, 0.78f, 1.0f), "SCENE HIERARCHY");
      ImGui::SameLine();
      ImGui::TextDisabled("%zu total",
                          studio.sprites.size() + studio.objects.size());
      ImGui::Separator();

      static char hierarchyFilter[128] = {};
      ImGui::SetNextItemWidth(-1.0f);
      ImGui::InputTextWithHint("##HierarchySearch", "  Search scene objects...",
                               hierarchyFilter, sizeof(hierarchyFilter));
      const std::string filter = hierarchyFilter;
      const auto matchesFilter = [&filter](const std::string &name) {
        if (filter.empty())
          return true;
        auto lower = [](std::string value) {
          std::transform(value.begin(), value.end(), value.begin(),
                         [](unsigned char c) {
                           return static_cast<char>(std::tolower(c));
                         });
          return value;
        };
        return lower(name).find(lower(filter)) != std::string::npos;
      };

      if (ImGui::CollapsingHeader("2D Objects",
                                  ImGuiTreeNodeFlags_DefaultOpen)) {
        for (int i = 0; i < static_cast<int>(studio.sprites.size()); ++i) {
          const Sprite &sprite = studio.sprites[i];
          if (!matchesFilter(sprite.name))
            continue;
          ImGui::PushID(100000 + i);
          const bool selected =
              studio.activeMode == 0 && studio.selected2D == i;
          const std::string label = std::string("[2D]  ") + sprite.name;
          if (ImGui::Selectable(label.c_str(), selected)) {
            studio.activeMode = 0;
            studio.selected2D = i;
          }
          ImGui::PopID();
        }
        if (ImGui::Button("+ Add 2D Object", ImVec2(-1.0f, 0.0f))) {
          Sprite sprite;
          sprite.name =
              "Rectangle " + std::to_string(studio.sprites.size() + 1);
          studio.sprites.push_back(sprite);
          studio.selected2D = static_cast<int>(studio.sprites.size()) - 1;
          studio.activeMode = 0;
        }
      }

      if (ImGui::CollapsingHeader("3D Objects",
                                  ImGuiTreeNodeFlags_DefaultOpen)) {
        for (int i = 0; i < static_cast<int>(studio.objects.size()); ++i) {
          const Object3D &object = studio.objects[i];
          if (!matchesFilter(object.name))
            continue;
          ImGui::PushID(200000 + i);
          const bool selected =
              studio.activeMode == 1 && studio.selected3D == i;
          const std::string label =
              (object.parentName.empty() ? "" : "    ") +
              std::string(
                  object.isCamera
                      ? "[CAM] "
                      : (object.isLight
                             ? "[LIGHT] "
                             : (object.isModel ? "[MODEL] " : "[3D]  "))) +
              object.name;
          if (ImGui::Selectable(label.c_str(), selected)) {
            studio.activeMode = 1;
            studio.selected3D = i;
          }
          ImGui::PopID();
        }
        if (ImGui::Button("+ Add 3D Cube", ImVec2(-1.0f, 0.0f))) {
          Object3D object;
          object.name = MakeUniqueStudioObjectName(studio, "Cube");
          studio.objects.push_back(object);
          studio.selected3D = static_cast<int>(studio.objects.size()) - 1;
          studio.activeMode = 1;
        }
      }

      ImGui::Separator();
      // Common object actions operate on the currently selected domain.
      const bool has2D =
          studio.activeMode == 0 && studio.selected2D >= 0 &&
          studio.selected2D < static_cast<int>(studio.sprites.size());
      const bool has3D =
          studio.activeMode == 1 && studio.selected3D >= 0 &&
          studio.selected3D < static_cast<int>(studio.objects.size());
      ImGui::BeginDisabled(!has2D && !has3D);
      if (ImGui::Button("Duplicate", ImVec2(-1.0f, 0.0f))) {
        if (has2D) {
          Sprite copy = studio.sprites[studio.selected2D];
          copy.name += " Copy";
          copy.position += glm::vec2(24.0f, 24.0f);
          studio.sprites.push_back(copy);
          studio.selected2D = static_cast<int>(studio.sprites.size()) - 1;
        } else if (has3D) {
          Object3D copy = studio.objects[studio.selected3D];
          copy.name = MakeUniqueStudioObjectName(studio, copy.name + " Copy");
          copy.position += glm::vec3(0.5f, 0.0f, 0.5f);
          studio.objects.push_back(copy);
          studio.selected3D = static_cast<int>(studio.objects.size()) - 1;
        }
      }
      if (ImGui::Button("Delete Selected", ImVec2(-1.0f, 0.0f))) {
        if (has2D) {
          studio.sprites.erase(studio.sprites.begin() + studio.selected2D);
          studio.selected2D =
              studio.sprites.empty()
                  ? -1
                  : std::min(studio.selected2D,
                             static_cast<int>(studio.sprites.size()) - 1);
        } else if (has3D) {
          studio.objects.erase(studio.objects.begin() + studio.selected3D);
          studio.selected3D =
              studio.objects.empty()
                  ? -1
                  : std::min(studio.selected3D,
                             static_cast<int>(studio.objects.size()) - 1);
        }
      }
      ImGui::EndDisabled();
      ImGui::Checkbox("2D Gravity", &studio.gravity);
      ImGui::End();
    }

    ImGui::Begin("Inspector");
    ImGui::BeginDisabled(gPlayMode.playing);
    ImGui::TextColored(ImVec4(0.36f, 0.86f, 0.78f, 1.0f), "INSPECTOR");
    ImGui::SameLine();
    ImGui::TextDisabled(studio.activeMode == 0 ? "/ 2D OBJECT" : "/ 3D OBJECT");
    ImGui::Separator();
    if (studio.activeMode == 0)
      Engine2D::Inspector(studio);
    else {
      Engine3D::Inspector(studio);
    }
    ImGui::EndDisabled();
    ImGui::End();

    // MyLogic's visual IF/THEN editor was defined but never called.
    // Keep it as a dedicated window so it is always reachable.
    DrawLogicEditor(logic, studio, objects, selectedObject);

    // Workspace rendering is independent of whether the optional tools
    // panel is open, so closing that panel never removes the active canvas.
    if (studio.activeMode == 0)
      Engine2D::Draw(studio);
    else
      Engine3D::Draw(studio);

    const bool wantsStudioFirstPersonRelativeMouse =
        studio.activeMode == 1 && studio.playing &&
        studio.activeCamera3D >= 0 &&
        studio.activeCamera3D < static_cast<int>(studio.objects.size()) &&
        studio.objects[studio.activeCamera3D].isCamera &&
        studio.objects[studio.activeCamera3D].camera.controller ==
            StudioCameraController::FirstPerson;
    const bool wantsSceneFirstPersonRelativeMouse =
        gPlayMode.playing && gPlayMode.activeCameraObject >= 0 &&
        gPlayMode.activeCameraObject < static_cast<int>(objects.size()) &&
        objects[gPlayMode.activeCameraObject].isCamera &&
        objects[gPlayMode.activeCameraObject].camera.enabled &&
        objects[gPlayMode.activeCameraObject].camera.controller ==
            CameraControllerType::FirstPerson;
    const bool wantsFirstPersonRelativeMouse =
        wantsStudioFirstPersonRelativeMouse ||
        wantsSceneFirstPersonRelativeMouse;
    const bool windowHasFocus =
        (SDL_GetWindowFlags(window) & SDL_WINDOW_INPUT_FOCUS) != 0;
    const bool shouldCaptureMouse =
        wantsFirstPersonRelativeMouse && windowHasFocus;
    if (shouldCaptureMouse != firstPersonRelativeMouseEnabled) {
      if (SDL_SetWindowRelativeMouseMode(window, shouldCaptureMouse)) {
        firstPersonRelativeMouseEnabled = shouldCaptureMouse;
      } else {
        studio.Log(std::string("Mouse capture failed: ") + SDL_GetError());
        firstPersonRelativeMouseEnabled = false;
      }
    }

    if (showAssets)
      Assets::Draw(studio);

    // ----------------------------------------------------
    // Scene viewport (full original 3D editor)
    // ----------------------------------------------------

    if (false && studio.activeMode == 1 && showLegacyPanels) {
      ImGui::Begin("Legacy 3D Workspace");

      ImVec2 viewportSize = ImGui::GetContentRegionAvail();

      int viewportWidth = std::max(1, static_cast<int>(viewportSize.x));

      int viewportHeight = std::max(1, static_cast<int>(viewportSize.y));

      // TRANSFORM TOOLS / GIZMOS

      //
      // The scene now uses visible XYZ gizmos for move/rotate/scale.
      // Numeric shortcuts remain for quick tool switching.
      //
      // The important part is that the renderer does NOT need a
      // separate "move object" rendering system.
      //
      // We change:
      //
      //     position / rotation / scale
      //             ↓
      //        MODEL MATRIX
      //             ↓
      //          rendering
      //
      // Camera movement works similarly, except the camera affects
      // the VIEW matrix.
      //
      // Transform tools are selected with the on-screen toolbar.
      // Object transforms are performed by dragging visible gizmo handles.
      // Camera navigation remains available in Camera mode and by mouse.

      const char *modeName =
          gGizmo.mode == GizmoMode::Move
              ? "Move"
              : (gGizmo.mode == GizmoMode::Rotate ? "Rotate" : "Scale");
      ImGui::Text("Active tool: %s", transformMode == 4 ? "Camera" : modeName);
      ImGui::TextUnformatted("Mouse: select and drag gizmo handles    "
                             "Right-drag: look    Scroll: zoom");
      ImGui::Separator();

      // Recompute the remaining Scene area after the toolbar.
      viewportSize = ImGui::GetContentRegionAvail();
      viewportWidth = std::max(1, static_cast<int>(viewportSize.x));
      viewportHeight = std::max(1, static_cast<int>(viewportSize.y));

      // The invisible button occupies exactly the 3D image area and
      // provides mouse hit-testing for selection and gizmo dragging.
      ImVec2 sceneImagePos = ImGui::GetCursorScreenPos();
      ImGui::InvisibleButton("SceneViewportInput", viewportSize);
      bool sceneHovered = ImGui::IsItemHovered();

      float aspect = static_cast<float>(viewportWidth) /
                     static_cast<float>(viewportHeight);

      // ------------------------------------------------------------
      // PROJECTION MATRIX
      // ------------------------------------------------------------
      //
      // The projection matrix converts 3D camera-space coordinates
      // into the perspective representation that eventually becomes
      // the screen image.
      //
      // 60 degrees = field of view.
      // aspect       = width / height.
      // 0.05         = nearest visible distance.
      // 500.0        = farthest visible distance.
      // ------------------------------------------------------------
      glm::mat4 projection =
          glm::perspective(glm::radians(60.0f), aspect, 0.05f, WorldFarClip());

      // ------------------------------------------------------------
      // VIEW MATRIX
      // ------------------------------------------------------------
      //
      // The camera has a position and direction.
      //
      // camera.View() creates the VIEW matrix, which converts:
      //
      //     WORLD SPACE → CAMERA SPACE
      //
      // Conceptually, if the camera moves right, the world appears
      // to move left. This is why the camera transformation is
      // effectively inverted when building the view transformation.
      // ------------------------------------------------------------
      glm::mat4 view = camera.View();

      // ------------------------------------------------------------
      // MOUSE RAYCASTING
      // ------------------------------------------------------------
      //
      // The mouse position is converted from the Scene viewport into
      // normalized device coordinates. We then unproject two points:
      // one on the near plane and one on the far plane. The line between
      // those points becomes our world-space ray.
      // ------------------------------------------------------------
      hoveredObject = -1;

      if (sceneHovered) {
        Ray mouseRay =
            MakeMouseRay(ImGui::GetIO().MousePos, sceneImagePos, viewportWidth,
                         viewportHeight, view, projection);

        // Terrain editing is independent of object selection. Holding the
        // left mouse button stamps the selected brush onto the terrain.
        if (!gPlayMode.playing && gTerrainBrushEnabled &&
            gTerrainBrushMode >= 0 && gTerrainBrushMode <= 3 &&
            ImGui::IsMouseDown(ImGuiMouseButton_Left) && !gGizmo.dragging) {
          float terrainHitT = 0.0f;
          if (IntersectRayWorldTerrain(mouseRay, terrainHitT)) {
            const glm::vec3 hit =
                mouseRay.origin + mouseRay.direction * terrainHitT;
            const glm::vec2 current(hit.x, hit.z);
            const glm::vec2 previous(gTerrainLastBrushPoint.x,
                                     gTerrainLastBrushPoint.z);
            const bool firstStamp = gTerrainLastBrushPoint.x > 1.0e19f;
            if (firstStamp ||
                glm::distance(current, previous) >=
                    std::max(0.75f, gTerrainBrushRadius * 0.18f)) {
              ApplyTerrainBrush(hit);
              gTerrainLastBrushPoint = hit;
            }
          }
        }
        if (!ImGui::IsMouseDown(ImGuiMouseButton_Left))
          gTerrainLastBrushPoint = glm::vec3(1.0e20f);

        float closestDistance = 0.0f;
        hoveredObject = RaycastScene(objects, mouseRay, closestDistance);

        bool gizmoConsumedClick = false;
        // Never leave a stale highlighted/active handle when the cursor
        // leaves the viewport or the editor is running the simulation.
        if (!sceneHovered || gPlayMode.playing) {
          gGizmo.hotAxis = GizmoAxis::None;
          if (gPlayMode.playing) {
            gGizmo.dragging = false;
            gGizmo.activeAxis = GizmoAxis::None;
          }
        }
        if (sceneHovered && !gPlayMode.playing && selectedObject >= 0 &&
            selectedObject < static_cast<int>(objects.size()) &&
            objects[selectedObject].primitive != PrimitiveType::Terrain) {
          gGizmo.hotAxis = PickGizmoAxis(
              ImGui::GetIO().MousePos, objects[selectedObject].transform, view,
              projection, sceneImagePos, viewportWidth, viewportHeight,
              gGizmo.mode);

          if (ImGui::IsMouseClicked(ImGuiMouseButton_Left) &&
              gGizmo.hotAxis != GizmoAxis::None) {
            gizmoConsumedClick = BeginGizmoDrag(
                mouseRay, objects[selectedObject].transform, camera);
          }
        } else {
          gGizmo.hotAxis = GizmoAxis::None;
        }

        // Left click selects the nearest object unless the gizmo consumed the
        // click.
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Left) &&
            !gizmoConsumedClick) {
          if (hoveredObject >= 0)
            selectedObject = hoveredObject;

          for (int i = 0; i < static_cast<int>(objects.size()); ++i)
            objects[i].selected = (i == selectedObject);

          if (hoveredObject >= 0)
            gAudio.PlayTone(580.0f, 0.035f, 0.045f);
        }
      }

      // ------------------------------------------------------------
      // CAMERA LOOKING
      // ------------------------------------------------------------
      //
      // Right mouse button + mouse movement rotates the camera.
      // ImGui gives us MouseDelta, meaning how far the mouse moved
      // since the previous frame.
      // ------------------------------------------------------------
      const bool firstPersonCameraLook =
          gPlayMode.playing && gPlayMode.activeCameraObject >= 0 &&
          gPlayMode.activeCameraObject < static_cast<int>(objects.size()) &&
          objects[gPlayMode.activeCameraObject].isCamera &&
          objects[gPlayMode.activeCameraObject].camera.controller ==
              CameraControllerType::FirstPerson;
      if (firstPersonCameraLook ||
          (sceneHovered && ImGui::IsMouseDown(ImGuiMouseButton_Right))) {
        glm::vec2 delta(0.0f);
        if (firstPersonCameraLook) {
          // Relative SDL motion works with a locked cursor and does not
          // depend on ImGui hover state or reaching a viewport edge.
          delta = gSceneFirstPersonMouseDelta;
          gSceneFirstPersonMouseDelta = glm::vec2(0.0f);
        } else {
          const ImVec2 imguiDelta = ImGui::GetIO().MouseDelta;
          delta = glm::vec2(imguiDelta.x, imguiDelta.y);
        }
        if (gPlayMode.playing && gPlayMode.activeCameraObject >= 0 &&
            gPlayMode.activeCameraObject < static_cast<int>(objects.size()) &&
            objects[gPlayMode.activeCameraObject].isCamera) {
          SceneObject &active = objects[gPlayMode.activeCameraObject];
          const float sensitivity =
              std::clamp(active.camera.mouseSensitivity, 0.01f, 1.0f);
          if (active.camera.controller == CameraControllerType::FirstPerson ||
              active.camera.controller == CameraControllerType::ThirdPerson ||
              active.camera.controller == CameraControllerType::Manual) {
            if (active.camera.controller == CameraControllerType::ThirdPerson) {
              active.camera.orbitYaw -= delta.x * sensitivity;
              active.camera.orbitPitch =
                  ClampF(active.camera.orbitPitch + delta.y * sensitivity,
                         -75.0f, 75.0f);
            } else {
              active.transform.rotation.y -= delta.x * sensitivity;
              active.transform.rotation.x =
                  ClampF(active.transform.rotation.x + delta.y * sensitivity,
                         -89.0f, 89.0f);
            }
          }
        } else {
          camera.yaw += delta.x * camera.mouseSensitivity;
          camera.pitch = ClampF(
              camera.pitch - delta.y * camera.mouseSensitivity, -89.0f, 89.0f);
        }
      }

      // ------------------------------------------------------------
      // GIZMO DRAGGING
      // ------------------------------------------------------------
      if (gGizmo.dragging && selectedObject >= 0 &&
          selectedObject < static_cast<int>(objects.size())) {
        SceneObject &object = objects[selectedObject];

        if (!ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
          gGizmo.dragging = false;
          gGizmo.activeAxis = GizmoAxis::None;
        } else {
          Ray dragRay =
              MakeMouseRay(ImGui::GetIO().MousePos, sceneImagePos,
                           viewportWidth, viewportHeight, view, projection);

          const glm::vec3 axis = gGizmo.dragStartAxisWorld;
          glm::vec3 planeNormal;
          if (gGizmo.mode == GizmoMode::Rotate) {
            planeNormal = axis;
          } else {
            planeNormal = glm::cross(axis, camera.Forward());
            if (glm::dot(planeNormal, planeNormal) < 0.000001f)
              planeNormal = glm::cross(axis, camera.Right());
          }
          planeNormal = glm::normalize(planeNormal);
          const bool applySnap = gGizmo.snapping;

          glm::vec3 hitPoint;
          if (IntersectRayPlanePoint(dragRay, gGizmo.dragStartPosition,
                                     planeNormal, hitPoint)) {
            if (gGizmo.mode == GizmoMode::Rotate) {
              glm::vec3 currentVector = hitPoint - gGizmo.dragStartPosition;
              currentVector -=
                  planeNormal * glm::dot(currentVector, planeNormal);
              if (glm::dot(currentVector, currentVector) > 0.000001f) {
                currentVector = glm::normalize(currentVector);
                const float sinAngle = glm::dot(
                    glm::cross(gGizmo.dragStartRotateVector, currentVector),
                    axis);
                const float cosAngle =
                    glm::dot(gGizmo.dragStartRotateVector, currentVector);
                float angleDegrees =
                    glm::degrees(std::atan2(sinAngle, cosAngle));
                if (applySnap && gGizmo.rotateSnap > 0.0f)
                  angleDegrees = std::round(angleDegrees / gGizmo.rotateSnap) *
                                 gGizmo.rotateSnap;
                object.transform.rotation = gGizmo.dragStartRotation;
                if (gGizmo.activeAxis == GizmoAxis::X)
                  object.transform.rotation.x += angleDegrees;
                if (gGizmo.activeAxis == GizmoAxis::Y)
                  object.transform.rotation.y += angleDegrees;
                if (gGizmo.activeAxis == GizmoAxis::Z)
                  object.transform.rotation.z += angleDegrees;
              }
            } else {
              float amount = glm::dot(hitPoint - gGizmo.dragStartHit, axis);
              if (gGizmo.mode == GizmoMode::Move) {
                if (applySnap && gGizmo.moveSnap > 0.0f)
                  amount =
                      std::round(amount / gGizmo.moveSnap) * gGizmo.moveSnap;
                object.transform.position =
                    gGizmo.dragStartPosition + axis * amount;
              } else {
                if (applySnap && gGizmo.scaleSnap > 0.0f)
                  amount =
                      std::round(amount / gGizmo.scaleSnap) * gGizmo.scaleSnap;
                const float factor = std::max(0.05f, 1.0f + amount * 0.20f);
                glm::vec3 base = gGizmo.dragStartScale;
                if (gGizmo.activeAxis == GizmoAxis::X)
                  base.x *= factor;
                if (gGizmo.activeAxis == GizmoAxis::Y)
                  base.y *= factor;
                if (gGizmo.activeAxis == GizmoAxis::Z)
                  base.z *= factor;
                object.transform.scale = glm::max(base, glm::vec3(0.05f));
              }
            }

            object.body.velocity = glm::vec3(0.0f);
            RefreshAutoPhysics(object);
          }
        }
      }

      // Editor scene navigation and object manipulation are mouse-only.
      // Right-drag rotates the camera; visible gizmo handles transform objects.

      if (gGizmo.dragging && selectedObject >= 0 &&
          selectedObject < static_cast<int>(objects.size()))
        CaptureHierarchyLocalTransform(objects, selectedObject);

      if (gPlayMode.playing && !gGizmo.dragging)
        UpdatePhysics(objects, deltaTime);

      UpdatePhysics2D(gPhysics2D, deltaTime);

      if (gPlayMode.playing) {
        MyLogic::Host logicHost =
            MakeLogicHost(objects, selectedObject, camera, studio);
        logic.Tick(logicHost, deltaTime);
        UpdateSceneCameraControllers(objects, deltaTime);
      }

      UpdateInfiniteWorld(camera);

      // ------------------------------------------------------------
      // UPDATE MATRICES AFTER INPUT
      // ------------------------------------------------------------
      //
      // Camera movement changed the camera.
      // Therefore we create a fresh VIEW matrix.
      //
      // The projection matrix also gets recreated here so it uses
      // the current Scene viewport aspect ratio.
      // ------------------------------------------------------------
      EditorCamera renderCamera = camera;
      if (gPlayMode.playing && gPlayMode.activeCameraObject >= 0 &&
          gPlayMode.activeCameraObject < static_cast<int>(objects.size())) {
        const SceneObject &activeCamera = objects[gPlayMode.activeCameraObject];
        if (activeCamera.isCamera && activeCamera.camera.enabled) {
          renderCamera.position = activeCamera.transform.position;
          renderCamera.yaw = -activeCamera.transform.rotation.y - 90.0f;
          renderCamera.pitch = -activeCamera.transform.rotation.x;
        }
      }

      view = renderCamera.View();

      float renderFov = 60.0f;
      float renderNear = 0.05f;
      float renderFar = WorldFarClip();
      if (gPlayMode.playing && gPlayMode.activeCameraObject >= 0 &&
          gPlayMode.activeCameraObject < static_cast<int>(objects.size()) &&
          objects[gPlayMode.activeCameraObject].isCamera) {
        const CameraComponent &c = objects[gPlayMode.activeCameraObject].camera;
        renderFov = c.fieldOfView;
        renderNear = c.nearClip;
        renderFar = c.farClip;
      }

      projection = glm::perspective(glm::radians(renderFov), aspect, renderNear,
                                    renderFar);

      // Put the cursor back where the image input rectangle began.
      ImGui::SetCursorScreenPos(sceneImagePos);

      // ----------------------------------------------------
      // Render 3D scene into the Scene panel framebuffer.
      // ----------------------------------------------------

      if (sceneFramebuffer.Create(viewportWidth, viewportHeight)) {
        glBindFramebuffer(GL_FRAMEBUFFER, sceneFramebuffer.framebuffer);

        glViewport(0, 0, sceneFramebuffer.width, sceneFramebuffer.height);

        glEnable(GL_DEPTH_TEST);
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        glFrontFace(GL_CCW);

        glClearColor(0.055f, 0.065f, 0.085f, 1.0f);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT |
                GL_STENCIL_BUFFER_BIT);

        aspect = static_cast<float>(sceneFramebuffer.width) /
                 static_cast<float>(sceneFramebuffer.height);
        projection =
            glm::perspective(glm::radians(60.0f), aspect, 0.05f, 500.0f);
        view = camera.View();

        // Procedural skybox background.
        // It is a fullscreen triangle, so depth testing and face
        // culling are disabled only for this draw.
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_CULL_FACE);

        glUseProgram(skyboxShader);
        glBindVertexArray(skyboxVAO);

        // The sky follows camera rotation but not camera translation.
        // That is what makes it behave like an infinitely distant sky.
        glm::mat4 inverseView = glm::inverse(view);
        glm::mat4 inverseProjection = glm::inverse(projection);

        glUniformMatrix4fv(glGetUniformLocation(skyboxShader, "uInvView"), 1,
                           GL_FALSE, glm::value_ptr(inverseView));

        glUniformMatrix4fv(glGetUniformLocation(skyboxShader, "uInvProjection"),
                           1, GL_FALSE, glm::value_ptr(inverseProjection));

        glUniform1f(glGetUniformLocation(skyboxShader, "uTime"),
                    static_cast<float>(SDL_GetTicks()) * 0.001f);

        glDrawArrays(GL_TRIANGLES, 0, 3);

        glBindVertexArray(0);

        glEnable(GL_CULL_FACE);
        glEnable(GL_DEPTH_TEST);

        glUseProgram(shader);
        glUniform1i(glGetUniformLocation(shader, "uUseBlinnPhong"),
                    studio.useBlinnPhong ? 1 : 0);
        const LightingSettings &light = studio.lighting;
        glUniform3fv(glGetUniformLocation(shader, "uSunDirection"), 1,
                     glm::value_ptr(light.sunDirection));
        glUniform3fv(glGetUniformLocation(shader, "uSunColor"), 1,
                     glm::value_ptr(light.sunColor));
        glUniform1f(glGetUniformLocation(shader, "uSunStrength"),
                    light.sunStrength);
        glUniform3fv(glGetUniformLocation(shader, "uPointPosition"), 1,
                     glm::value_ptr(light.pointPosition));
        glUniform3fv(glGetUniformLocation(shader, "uPointColor"), 1,
                     glm::value_ptr(light.pointColor));
        glUniform1f(glGetUniformLocation(shader, "uPointStrength"),
                    light.pointStrength);
        glUniform1f(glGetUniformLocation(shader, "uAmbientStrength"),
                    light.ambientStrength);
        glUniform1f(glGetUniformLocation(shader, "uSpecularStrength"),
                    light.specularStrength);
        glUniform1f(glGetUniformLocation(shader, "uShininess"),
                    light.shininess);
        glUniform1f(glGetUniformLocation(shader, "uExposure"), light.exposure);
        glUniform1f(glGetUniformLocation(shader, "uGamma"), light.gamma);

        // Scene light components override the matching global light slot.
        // The renderer currently evaluates one directional, one point and one
        // spot light.
        glm::vec3 spotPosition(0.0f), spotDirection(0.0f, -1.0f, 0.0f),
            spotColor(1.0f);
        float spotStrength = 0.0f, spotRange = 1.0f, spotInnerCos = 0.95f,
              spotOuterCos = 0.90f;
        for (const SceneObject &lightObject : objects) {
          if (!lightObject.components.light || !lightObject.light.enabled ||
              lightObject.isCamera)
            continue;
          const SceneLight &sceneLight = lightObject.light;
          if (sceneLight.type == SceneLightType::Directional) {
            glUniform3fv(glGetUniformLocation(shader, "uSunDirection"), 1,
                         glm::value_ptr(-glm::normalize(sceneLight.direction)));
            glUniform3fv(glGetUniformLocation(shader, "uSunColor"), 1,
                         glm::value_ptr(sceneLight.color));
            glUniform1f(glGetUniformLocation(shader, "uSunStrength"),
                        sceneLight.intensity);
          } else if (sceneLight.type == SceneLightType::Point) {
            glUniform3fv(glGetUniformLocation(shader, "uPointPosition"), 1,
                         glm::value_ptr(lightObject.transform.position));
            glUniform3fv(glGetUniformLocation(shader, "uPointColor"), 1,
                         glm::value_ptr(sceneLight.color));
            glUniform1f(glGetUniformLocation(shader, "uPointStrength"),
                        sceneLight.intensity);
          } else if (sceneLight.type == SceneLightType::Spot &&
                     spotStrength <= 0.0f) {
            spotPosition = lightObject.transform.position;
            spotDirection = glm::normalize(sceneLight.direction);
            spotColor = sceneLight.color;
            spotStrength = sceneLight.intensity;
            spotRange = std::max(0.5f, sceneLight.range);
            spotInnerCos = std::cos(glm::radians(sceneLight.innerAngle));
            spotOuterCos = std::cos(glm::radians(sceneLight.outerAngle));
          }
        }
        glUniform3fv(glGetUniformLocation(shader, "uSpotPosition"), 1,
                     glm::value_ptr(spotPosition));
        glUniform3fv(glGetUniformLocation(shader, "uSpotDirection"), 1,
                     glm::value_ptr(spotDirection));
        glUniform3fv(glGetUniformLocation(shader, "uSpotColor"), 1,
                     glm::value_ptr(spotColor));
        glUniform1f(glGetUniformLocation(shader, "uSpotStrength"),
                    spotStrength);
        glUniform1f(glGetUniformLocation(shader, "uSpotRange"), spotRange);
        glUniform1f(glGetUniformLocation(shader, "uSpotInnerCos"),
                    spotInnerCos);
        glUniform1f(glGetUniformLocation(shader, "uSpotOuterCos"),
                    spotOuterCos);

        // Grid.
        DrawGrid(shader, view, projection);

        // Objects.
        for (size_t objectIndex = 0; objectIndex < objects.size();
             ++objectIndex) {
          const SceneObject &object = objects[objectIndex];

          if (!object.visible)
            continue;

          if (!object.components.meshRenderer || object.isCamera)
            continue;

          glm::mat4 model = object.transform.Matrix();

          glUseProgram(shader);

          glUniformMatrix4fv(glGetUniformLocation(shader, "uModel"), 1,
                             GL_FALSE, glm::value_ptr(model));

          glUniformMatrix4fv(glGetUniformLocation(shader, "uView"), 1, GL_FALSE,
                             glm::value_ptr(view));

          glUniformMatrix4fv(glGetUniformLocation(shader, "uProjection"), 1,
                             GL_FALSE, glm::value_ptr(projection));

          glUniform3fv(glGetUniformLocation(shader, "uColor"), 1,
                       glm::value_ptr(object.color));

          glUniform3fv(glGetUniformLocation(shader, "uCameraPosition"), 1,
                       glm::value_ptr(renderCamera.position));

          float highlight = 0.0f;

          if (static_cast<int>(objectIndex) == hoveredObject)
            highlight += 0.65f;

          if (static_cast<int>(objectIndex) == selectedObject)
            highlight += 0.35f;

          glUniform1f(glGetUniformLocation(shader, "uHighlight"),
                      ClampF(highlight, 0.0f, 1.0f));
          glUniform1f(glGetUniformLocation(shader, "uMetallic"),
                      object.metallic);
          glUniform1f(glGetUniformLocation(shader, "uRoughness"),
                      object.roughness);
          glUniform1f(glGetUniformLocation(shader, "uAO"),
                      object.ambientOcclusion);
          glUniform1f(glGetUniformLocation(shader, "uExposure"),
                      studio.lighting.exposure);
          glUniform1f(glGetUniformLocation(shader, "uGamma"),
                      studio.lighting.gamma);
          glUniform1f(glGetUniformLocation(shader, "uAmbientStrength"),
                      studio.lighting.ambientStrength);

          if (object.primitive == PrimitiveType::Terrain)
            continue;

          switch (object.primitive) {
          case PrimitiveType::Cube:
            cube.Draw();
            break;
          case PrimitiveType::Sphere:
            sphere.Draw();
            break;
          case PrimitiveType::Cylinder:
            cylinder.Draw();
            break;
          case PrimitiveType::Cone:
            cone.Draw();
            break;
          case PrimitiveType::Plane:
            plane.Draw();
            break;
          case PrimitiveType::Terrain:
            break;
          }
        }

        // Infinite terrain chunks + placeholder cube objects.
        // Frustum culling rejects chunks/cubes that cannot be visible.
        // Back-face culling remains enabled for all terrain meshes.
        const ViewFrustum worldFrustum = ExtractFrustum(projection * view);

        glUseProgram(shader);
        glUniformMatrix4fv(glGetUniformLocation(shader, "uView"), 1, GL_FALSE,
                           glm::value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(shader, "uProjection"), 1,
                           GL_FALSE, glm::value_ptr(projection));
        glUniform3fv(glGetUniformLocation(shader, "uCameraPosition"), 1,
                     glm::value_ptr(renderCamera.position));
        glUniform1f(glGetUniformLocation(shader, "uHighlight"), 0.0f);
        glUniform1f(glGetUniformLocation(shader, "uMetallic"), 0.0f);
        glUniform1f(glGetUniformLocation(shader, "uRoughness"), 0.92f);
        glUniform1f(glGetUniformLocation(shader, "uAO"), 1.0f);
        glUniform1f(glGetUniformLocation(shader, "uExposure"),
                    studio.lighting.exposure);
        glUniform1f(glGetUniformLocation(shader, "uGamma"),
                    studio.lighting.gamma);
        glUniform1f(glGetUniformLocation(shader, "uAmbientStrength"),
                    studio.lighting.ambientStrength);

        if (gWorldSettings.enabled) {
          for (const WorldTerrainChunk &chunk : gWorldChunks) {
            if (!AABBInFrustum(worldFrustum, chunk.boundsMin, chunk.boundsMax))
              continue;

            const glm::mat4 model =
                glm::translate(glm::mat4(1.0f), chunk.worldOrigin);

            glUniformMatrix4fv(glGetUniformLocation(shader, "uModel"), 1,
                               GL_FALSE, glm::value_ptr(model));

            glUniform3f(glGetUniformLocation(shader, "uColor"), 1.0f, 1.0f,
                        1.0f);
            chunk.mesh.Draw();
          }

          for (const WorldObjectInstance &object : gWorldObjects) {
            const glm::vec3 halfExtent = object.scale;
            const glm::vec3 minBounds = object.position - halfExtent;
            const glm::vec3 maxBounds = object.position + halfExtent;

            if (!AABBInFrustum(worldFrustum, minBounds, maxBounds))
              continue;

            glm::mat4 model = glm::translate(glm::mat4(1.0f), object.position);
            model = glm::rotate(model, object.rotationY, glm::vec3(0, 1, 0));
            model = glm::scale(model, object.scale);

            glUniformMatrix4fv(glGetUniformLocation(shader, "uModel"), 1,
                               GL_FALSE, glm::value_ptr(model));

            glUniform3fv(glGetUniformLocation(shader, "uColor"), 1,
                         glm::value_ptr(object.color));

            if (object.objectType == "Tree") {
              glm::mat4 trunk = glm::translate(
                  glm::mat4(1.0f),
                  object.position +
                      glm::vec3(0.0f, object.scale.y * 0.45f, 0.0f));
              trunk = glm::rotate(trunk, object.rotationY, glm::vec3(0, 1, 0));
              trunk = glm::scale(trunk, glm::vec3(object.scale.x * 0.28f,
                                                  object.scale.y * 1.2f,
                                                  object.scale.z * 0.28f));
              glUniformMatrix4fv(glGetUniformLocation(shader, "uModel"), 1,
                                 GL_FALSE, glm::value_ptr(trunk));
              glUniform3f(glGetUniformLocation(shader, "uColor"), 0.28f, 0.15f,
                          0.07f);
              cube.Draw();
              glm::mat4 crown = glm::translate(
                  glm::mat4(1.0f),
                  object.position +
                      glm::vec3(0.0f, object.scale.y * 1.25f, 0.0f));
              crown = glm::rotate(crown, object.rotationY, glm::vec3(0, 1, 0));
              crown = glm::scale(crown,
                                 object.scale * glm::vec3(1.5f, 1.35f, 1.5f));
              glUniformMatrix4fv(glGetUniformLocation(shader, "uModel"), 1,
                                 GL_FALSE, glm::value_ptr(crown));
              glUniform3fv(glGetUniformLocation(shader, "uColor"), 1,
                           glm::value_ptr(object.color));
              cube.Draw();
            } else if (object.objectType == "Grass") {
              glm::mat4 blade = glm::translate(
                  glm::mat4(1.0f),
                  object.position +
                      glm::vec3(0.0f, object.scale.y * 0.25f, 0.0f));
              blade = glm::rotate(blade, object.rotationY, glm::vec3(0, 1, 0));
              blade = glm::scale(blade,
                                 object.scale * glm::vec3(0.22f, 0.75f, 0.22f));
              glUniformMatrix4fv(glGetUniformLocation(shader, "uModel"), 1,
                                 GL_FALSE, glm::value_ptr(blade));
              cube.Draw();
            } else {
              glUniformMatrix4fv(glGetUniformLocation(shader, "uModel"), 1,
                                 GL_FALSE, glm::value_ptr(model));
              cube.Draw();
            }
          }
        }

        // --------------------------------------------------------
        // Editor transform gizmo. It is drawn after scene geometry so
        // the handles stay visible while editing, just like a typical
        // game-engine scene view.
        // --------------------------------------------------------
        if (!gPlayMode.playing && selectedObject >= 0 &&
            selectedObject < static_cast<int>(objects.size()) &&
            !objects[selectedObject].isCamera &&
            objects[selectedObject].primitive != PrimitiveType::Terrain &&
            objects[selectedObject].visible) {
          const float cameraDistance = glm::length(
              objects[selectedObject].transform.position - camera.position);
          DrawHitboxDebug(gizmoShader, view, projection,
                          objects[selectedObject]);
        }

        // Restore the default framebuffer before ImGui renders.
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        // The Scene render target can have a different size from the
        // application window. Restore the window viewport explicitly so
        // ImGui is never rendered using the Scene framebuffer dimensions.
        int windowPixelWidth = 0;
        int windowPixelHeight = 0;
        SDL_GetWindowSizeInPixels(window, &windowPixelWidth,
                                  &windowPixelHeight);

        glViewport(0, 0, std::max(1, windowPixelWidth),
                   std::max(1, windowPixelHeight));
      }

      // ImGui's texture coordinates are top-left oriented while
      // OpenGL textures are bottom-left oriented, so flip V.
      if (sceneFramebuffer.colorTexture) {
        ImGui::Image(static_cast<ImTextureID>(
                         static_cast<uintptr_t>(sceneFramebuffer.colorTexture)),
                     ImVec2(static_cast<float>(viewportWidth),
                            static_cast<float>(viewportHeight)),
                     ImVec2(0.0f, 1.0f), ImVec2(1.0f, 0.0f));
        // Draw editor gizmos as an ImGui overlay on top of the Scene image.
        // This is deliberately separate from the scene framebuffer so the
        // handles remain visible regardless of scene depth, material,
        // lighting, or framebuffer draw state.
        if (!gPlayMode.playing && selectedObject >= 0 &&
            selectedObject < static_cast<int>(objects.size()) &&
            !objects[selectedObject].isCamera &&
            objects[selectedObject].primitive != PrimitiveType::Terrain &&
            objects[selectedObject].visible) {
          ImDrawList *draw = ImGui::GetWindowDrawList();
          const Transform &gizmoTransform = objects[selectedObject].transform;
          ImVec2 center;
          if (ProjectWorldToViewport(gizmoTransform.position, view, projection,
                                     sceneImagePos, viewportWidth,
                                     viewportHeight, center)) {
            const float cameraDistance =
                glm::length(gizmoTransform.position - camera.position);
            const float worldLength =
                ClampF(cameraDistance * 0.18f, 1.5f, 7.0f);
            const GizmoAxis gizmoAxes[3] = {GizmoAxis::X, GizmoAxis::Y,
                                            GizmoAxis::Z};
            const ImU32 axisColors[3] = {IM_COL32(245, 55, 55, 255),
                                         IM_COL32(65, 235, 95, 255),
                                         IM_COL32(65, 130, 255, 255)};
            const float dpiScale = ImGui::GetIO().FontGlobalScale > 0.0f
                                       ? ImGui::GetIO().FontGlobalScale
                                       : 1.0f;
            for (int axisIndex = 0; axisIndex < 3; ++axisIndex) {
              const GizmoAxis axis = gizmoAxes[axisIndex];
              const glm::vec3 direction =
                  GizmoWorldAxis(gizmoTransform, axis, gGizmo.localSpace);
              ImVec2 endpoint;
              if (!ProjectWorldToViewport(
                      gizmoTransform.position + direction * worldLength, view,
                      projection, sceneImagePos, viewportWidth, viewportHeight,
                      endpoint))
                continue;
              ImU32 color =
                  (axis == gGizmo.hotAxis || axis == gGizmo.activeAxis)
                      ? IM_COL32(255, 255, 255, 255)
                      : axisColors[axisIndex];
              const float thickness =
                  (axis == gGizmo.hotAxis || axis == gGizmo.activeAxis) ? 5.0f
                                                                        : 3.5f;
              if (gGizmo.mode == GizmoMode::Move) {
                draw->AddLine(center, endpoint, color, thickness);
                const ImVec2 delta(endpoint.x - center.x,
                                   endpoint.y - center.y);
                const float len =
                    std::sqrt(delta.x * delta.x + delta.y * delta.y);
                if (len > 1.0f) {
                  const ImVec2 unit(delta.x / len, delta.y / len);
                  const ImVec2 side(-unit.y, unit.x);
                  const ImVec2 base(endpoint.x - unit.x * 13.0f * dpiScale,
                                    endpoint.y - unit.y * 13.0f * dpiScale);
                  draw->AddTriangleFilled(
                      endpoint,
                      ImVec2(base.x + side.x * 6.0f * dpiScale,
                             base.y + side.y * 6.0f * dpiScale),
                      ImVec2(base.x - side.x * 6.0f * dpiScale,
                             base.y - side.y * 6.0f * dpiScale),
                      color);
                }
              } else if (gGizmo.mode == GizmoMode::Scale) {
                draw->AddLine(center, endpoint, color, thickness);
                draw->AddRectFilled(ImVec2(endpoint.x - 5.5f * dpiScale,
                                           endpoint.y - 5.5f * dpiScale),
                                    ImVec2(endpoint.x + 5.5f * dpiScale,
                                           endpoint.y + 5.5f * dpiScale),
                                    color);
              }
            }
            if (gGizmo.mode == GizmoMode::Rotate) {
              for (int axisIndex = 0; axisIndex < 3; ++axisIndex) {
                const glm::vec3 normal = GizmoWorldAxis(
                    gizmoTransform, gizmoAxes[axisIndex], gGizmo.localSpace);
                glm::vec3 u = glm::cross(normal, std::abs(normal.y) < 0.95f
                                                     ? glm::vec3(0, 1, 0)
                                                     : glm::vec3(1, 0, 0));
                if (glm::dot(u, u) < 1.0e-6f)
                  continue;
                u = glm::normalize(u);
                const glm::vec3 v = glm::normalize(glm::cross(normal, u));
                ImVec2 previous;
                bool havePrevious = false;
                for (int segment = 0; segment <= 96; ++segment) {
                  const float angle =
                      2.0f * PI * static_cast<float>(segment) / 96.0f;
                  ImVec2 point;
                  const glm::vec3 world =
                      gizmoTransform.position +
                      (u * std::cos(angle) + v * std::sin(angle)) * worldLength;
                  if (!ProjectWorldToViewport(world, view, projection,
                                              sceneImagePos, viewportWidth,
                                              viewportHeight, point)) {
                    havePrevious = false;
                    continue;
                  }
                  if (havePrevious) {
                    const ImU32 color =
                        (gizmoAxes[axisIndex] == gGizmo.hotAxis ||
                         gizmoAxes[axisIndex] == gGizmo.activeAxis)
                            ? IM_COL32(255, 255, 255, 255)
                            : axisColors[axisIndex];
                    draw->AddLine(previous, point, color, 3.0f);
                  }
                  previous = point;
                  havePrevious = true;
                }
              }
            }
            draw->AddCircleFilled(center, 5.0f * dpiScale,
                                  IM_COL32(245, 245, 245, 255));
            draw->AddCircle(center, 8.0f * dpiScale, IM_COL32(25, 25, 25, 255),
                            24, 1.5f);
          }
        }
      } else {
        // SceneFramebuffer::Create() already reports the OpenGL
        // framebuffer status to stderr. Keep the UI alive and make the
        // failure visible instead of attempting to render from it.
        ImGui::TextUnformatted("Scene framebuffer could not be created.");

        int windowPixelWidth = 0;
        int windowPixelHeight = 0;
        SDL_GetWindowSizeInPixels(window, &windowPixelWidth,
                                  &windowPixelHeight);

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glViewport(0, 0, std::max(1, windowPixelWidth),
                   std::max(1, windowPixelHeight));
      }

      ImGui::End();
    } // 3D workspace viewport

    // ----------------------------------------------------
    // Render ImGui
    // ----------------------------------------------------

    FoundationCppWorkspace::Draw(logic, studio);

    if (g_ShowFPS) {
      ImGui::SetNextWindowPos(
          ImVec2(ImGui::GetIO().DisplaySize.x - 190.0f, 10.0f),
          ImGuiCond_Always);

      ImGui::SetNextWindowBgAlpha(0.8f);

      ImGui::Begin("Performance##FPS", nullptr,
                   ImGuiWindowFlags_NoDecoration |
                       ImGuiWindowFlags_AlwaysAutoResize |
                       ImGuiWindowFlags_NoInputs);

      ImGui::Text("FPS: %.0f", currentFPS);
      ImGui::Text("Frame time: %.2f ms", frameTimeMs);

      ImGui::End();
    }

    ImGui::Render();

    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    SDL_GL_SwapWindow(window);
  }

  // --------------------------------------------------------
  // Cleanup
  // --------------------------------------------------------

  for (WorldTerrainChunk &chunk : gWorldChunks)
    chunk.Destroy();
  gWorldChunks.clear();
  gWorldObjects.clear();
  gWorldObjectGrid.clear();

  // Release module-owned GL resources before destroying this context.
  Assets::Shutdown(studio);
  Engine3D::Shutdown(studio);
  Engine2D::Shutdown(studio);

  sceneFramebuffer.Destroy();

  cube.Destroy();
  sphere.Destroy();
  cylinder.Destroy();
  cone.Destroy();
  plane.Destroy();
  terrain.Destroy();

  if (skyboxVAO)
    glDeleteVertexArrays(1, &skyboxVAO);

  gAudio.Destroy();

  glDeleteProgram(gizmoShader);
  glDeleteProgram(skyboxShader);
  glDeleteProgram(shader);

  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplSDL3_Shutdown();

  ImGui::DestroyContext();

  if (firstPersonRelativeMouseEnabled)
    SDL_SetWindowRelativeMouseMode(window, false);

  SDL_GL_DestroyContext(glContext);

  SDL_DestroyWindow(window);

  SDL_Quit();

  return 0;
}

// ===== ORIGINAL FILE: behaviour_system.cpp =====

namespace MyLogic {
namespace FoundationBehaviourDetail {

struct Arg {
  enum class Type { String, Number, Boolean, Call } type = Type::String;
  std::string text;
  float number = 0.0f;
  bool boolean = false;
  struct CallData;
  std::shared_ptr<CallData> nested;
};
struct Call {
  std::string name;
  std::vector<Arg> args;
};
struct Arg::CallData {
  Call call;
};

class ExpressionParser {
public:
  explicit ExpressionParser(const std::string &source) : s(source) {}
  bool Parse(float &out) {
    pos = 0;
    bool ok = Expr(out);
    Skip();
    return ok && pos == s.size() && std::isfinite(out);
  }

private:
  const std::string &s;
  size_t pos = 0;
  void Skip() {
    while (pos < s.size() && std::isspace((unsigned char)s[pos]))
      ++pos;
  }
  bool Expr(float &v) {
    if (!Term(v))
      return false;
    for (;;) {
      Skip();
      if (pos >= s.size() || (s[pos] != '+' && s[pos] != '-'))
        return true;
      char op = s[pos++];
      float r = 0;
      if (!Term(r))
        return false;
      v = op == '+' ? v + r : v - r;
    }
  }
  bool Term(float &v) {
    if (!Unary(v))
      return false;
    for (;;) {
      Skip();
      if (pos >= s.size() || (s[pos] != '*' && s[pos] != '/'))
        return true;
      char op = s[pos++];
      float r = 0;
      if (!Unary(r))
        return false;
      if (op == '/' && std::abs(r) < 1e-8f)
        return false;
      v = op == '*' ? v * r : v / r;
    }
  }
  bool Unary(float &v) {
    Skip();
    if (pos < s.size() && (s[pos] == '+' || s[pos] == '-')) {
      char op = s[pos++];
      if (!Unary(v))
        return false;
      if (op == '-')
        v = -v;
      return true;
    }
    if (pos < s.size() && s[pos] == '(') {
      ++pos;
      if (!Expr(v))
        return false;
      Skip();
      if (pos >= s.size() || s[pos++] != ')')
        return false;
      return true;
    }
    size_t start = pos;
    while (pos < s.size() &&
           (std::isdigit((unsigned char)s[pos]) || s[pos] == '.' ||
            s[pos] == 'e' || s[pos] == 'E' || s[pos] == '+' || s[pos] == '-')) {
      if ((s[pos] == '+' || s[pos] == '-') && pos > start &&
          s[pos - 1] != 'e' && s[pos - 1] != 'E')
        break;
      ++pos;
    }
    if (start == pos)
      return false;
    try {
      v = std::stof(s.substr(start, pos - start));
      return std::isfinite(v);
    } catch (...) {
      return false;
    }
  }
};

class Parser {
public:
  explicit Parser(const std::string &text) : source(text) {}
  bool Parse(std::vector<Call> &calls, std::vector<std::string> &errors) {
    calls.clear();
    while (true) {
      Skip();
      if (pos >= source.size())
        return true;
      if (source.compare(pos, 2, "//") == 0) {
        while (pos < source.size() && source[pos] != '\n')
          ++pos;
        continue;
      }
      if (source[pos] == ';') {
        ++pos;
        continue;
      }
      Call call;
      if (!ParseCall(call, errors))
        return false;
      calls.push_back(std::move(call));
      Skip();
      if (pos < source.size() && source[pos] == ';')
        ++pos;
      else if (pos < source.size() && source[pos] != '\n' &&
               source.compare(pos, 2, "//") != 0) {
        Error(errors, "Expected ';' after command");
        return false;
      }
    }
  }

private:
  const std::string &source;
  size_t pos = 0;
  void Skip() {
    while (pos < source.size() && std::isspace((unsigned char)source[pos]))
      ++pos;
  }
  void Error(std::vector<std::string> &e, const std::string &m) {
    size_t line = 1;
    for (size_t i = 0; i < pos && i < source.size(); ++i)
      if (source[i] == '\n')
        ++line;
    e.push_back("Line " + std::to_string(line) + ": " + m);
  }
  bool ParseCall(Call &out, std::vector<std::string> &errors) {
    Skip();
    size_t start = pos;
    if (pos >= source.size() ||
        !(std::isalpha((unsigned char)source[pos]) || source[pos] == '_')) {
      Error(errors, "Expected a function name");
      return false;
    }
    while (pos < source.size() &&
           (std::isalnum((unsigned char)source[pos]) || source[pos] == '_'))
      ++pos;
    out.name = source.substr(start, pos - start);
    Skip();
    if (pos >= source.size() || source[pos++] != '(') {
      Error(errors, "Expected '(' after " + out.name);
      return false;
    }
    Skip();
    if (pos < source.size() && source[pos] == ')') {
      ++pos;
      return true;
    }
    for (;;) {
      Arg a;
      if (!ParseArg(a, errors))
        return false;
      out.args.push_back(std::move(a));
      Skip();
      if (pos >= source.size()) {
        Error(errors, "Missing ')' in " + out.name);
        return false;
      }
      if (source[pos] == ')') {
        ++pos;
        return true;
      }
      if (source[pos++] != ',') {
        Error(errors, "Expected ',' or ')' in " + out.name);
        return false;
      }
    }
  }
  bool ParseArg(Arg &out, std::vector<std::string> &errors) {
    Skip();
    if (pos >= source.size()) {
      Error(errors, "Expected an argument");
      return false;
    }
    if (source[pos] == '"' || source[pos] == '\'') {
      char quote = source[pos++];
      std::string value;
      while (pos < source.size() && source[pos] != quote) {
        if (source[pos] == '\\' && pos + 1 < source.size())
          ++pos;
        value.push_back(source[pos++]);
      }
      if (pos >= source.size()) {
        Error(errors, "Unclosed string");
        return false;
      }
      ++pos;
      out.type = Arg::Type::String;
      out.text = value;
      return true;
    }
    if (std::isalpha((unsigned char)source[pos]) || source[pos] == '_') {
      size_t save = pos;
      while (pos < source.size() &&
             (std::isalnum((unsigned char)source[pos]) || source[pos] == '_'))
        ++pos;
      std::string id = source.substr(save, pos - save);
      Skip();
      if (pos < source.size() && source[pos] == '(') {
        pos = save;
        Call nested;
        if (!ParseCall(nested, errors))
          return false;
        out.type = Arg::Type::Call;
        out.nested = std::make_shared<Arg::CallData>();
        out.nested->call = std::move(nested);
        return true;
      }
      if (id == "true" || id == "false") {
        out.type = Arg::Type::Boolean;
        out.boolean = (id == "true");
        return true;
      }
      Error(errors, "Unexpected identifier '" + id + "'");
      return false;
    }
    size_t start = pos;
    int depth = 0;
    while (pos < source.size()) {
      char c = source[pos];
      if (c == '(')
        ++depth;
      else if (c == ')') {
        if (depth == 0)
          break;
        --depth;
      } else if (c == ',' && depth == 0)
        break;
      ++pos;
    }
    std::string expression = source.substr(start, pos - start);
    float value = 0;
    if (!ExpressionParser(expression).Parse(value)) {
      Error(errors, "Invalid number/expression '" + expression + "'");
      return false;
    }
    out.type = Arg::Type::Number;
    out.number = value;
    return true;
  }
};

std::string StringArg(const Call &c, size_t i,
                      const std::string &fallback = {}) {
  return i < c.args.size() && c.args[i].type == Arg::Type::String
             ? c.args[i].text
             : fallback;
}
float NumberArg(const Call &c, size_t i, float fallback = 0.0f) {
  if (i >= c.args.size())
    return fallback;
  if (c.args[i].type == Arg::Type::Number)
    return c.args[i].number;
  if (c.args[i].type == Arg::Type::Boolean)
    return c.args[i].boolean ? 1.0f : 0.0f;
  return fallback;
}
bool BoolArg(const Call &c, size_t i, bool fallback = false) {
  if (i >= c.args.size())
    return fallback;
  if (c.args[i].type == Arg::Type::Boolean)
    return c.args[i].boolean;
  if (c.args[i].type == Arg::Type::Number)
    return c.args[i].number != 0.0f;
  return fallback;
}
bool IsCallArg(const Call &c, size_t i) {
  return i < c.args.size() && c.args[i].type == Arg::Type::Call;
}

bool MakeAction(const Call &c, Action &a, const std::string &defaultTarget,
                const std::unordered_set<std::string> &customNames,
                std::vector<std::string> &errors) {
  auto need = [&](size_t n) {
    if (c.args.size() < n) {
      errors.push_back(c.name + ": not enough arguments");
      return false;
    }
    return true;
  };
  a.target = defaultTarget;
  const std::string &n = c.name;
  if (n == "Move" || n == "MoveTo" || n == "SetPosition" ||
      n == "SetRotation" || n == "SetScale" || n == "ApplyForce" ||
      n == "SetVelocity") {
    if (!need(4))
      return false;
    a.target = StringArg(c, 0, defaultTarget);
    a.vector = {NumberArg(c, 1), NumberArg(c, 2), NumberArg(c, 3)};
    if (n == "Move")
      a.kind = ActionKind::Move;
    else if (n == "MoveTo" || n == "SetPosition")
      a.kind = ActionKind::SetPosition;
    else if (n == "SetRotation")
      a.kind = ActionKind::SetRotation;
    else if (n == "SetScale")
      a.kind = ActionKind::SetScale;
    else if (n == "ApplyForce")
      a.kind = ActionKind::ApplyForce;
    else
      a.kind = ActionKind::SetVelocity;
    return true;
  }
  if (n == "MoveForward") {
    if (!need(2))
      return false;
    a.kind = ActionKind::MoveForward;
    a.target = StringArg(c, 0, defaultTarget);
    a.value = NumberArg(c, 1);
    return true;
  }
  if (n == "LookAt" || n == "FollowObject") {
    if (!need(2))
      return false;
    a.kind = n == "LookAt" ? ActionKind::LookAt : ActionKind::FollowObject;
    a.target = StringArg(c, 0, defaultTarget);
    a.other = StringArg(c, 1);
    a.value = n == "FollowObject" ? NumberArg(c, 2, 3.0f) : 0.0f;
    return true;
  }
  if (n == "Rotate") {
    if (!need(4))
      return false;
    a.kind = ActionKind::Rotate;
    a.target = StringArg(c, 0, defaultTarget);
    a.vector = {NumberArg(c, 1), NumberArg(c, 2), NumberArg(c, 3)};
    return true;
  }
  if (n == "SpawnObject") {
    if (!need(1))
      return false;
    a.kind = ActionKind::SpawnObject;
    a.text = StringArg(c, 0, "Cube");
    a.target = StringArg(c, 1, "");
    return true;
  }
  if (n == "DestroyObject" || n == "Destroy") {
    a.kind = ActionKind::DestroyObject;
    a.target = StringArg(c, 0, defaultTarget);
    if (a.target.empty()) {
      errors.push_back(n + ": no target object selected");
      return false;
    }
    return true;
  }
  if (n == "PlayTone") {
    if (!need(1))
      return false;
    a.kind = ActionKind::PlayTone;
    a.value = NumberArg(c, 0, 660.0f);
    a.vector.x = NumberArg(c, 1, 0.1f);
    return true;
  }
  if (n == "SetVariable" || n == "AddVariable") {
    if (!need(2))
      return false;
    a.kind =
        n == "SetVariable" ? ActionKind::SetVariable : ActionKind::AddVariable;
    a.target = StringArg(c, 0);
    a.value = NumberArg(c, 1);
    if (a.target.empty()) {
      errors.push_back(n + ": variable name is empty");
      return false;
    }
    return true;
  }
  if (n == "Jump") {
    if (!need(2))
      return false;
    a.kind = ActionKind::Jump;
    a.target = StringArg(c, 0, defaultTarget);
    a.value = NumberArg(c, 1, 8.0f);
    return true;
  }
  if (n == "SetGravity" || n == "ApplyGravity") {
    if (!need(2))
      return false;
    a.kind = ActionKind::SetGravity;
    a.target = StringArg(c, 0, defaultTarget);
    a.value = BoolArg(c, 1, true) ? 1.0f : 0.0f;
    return true;
  }
  if (n == "Teleport") {
    if (!need(4))
      return false;
    a.kind = ActionKind::Teleport;
    a.target = StringArg(c, 0, defaultTarget);
    a.vector = {NumberArg(c, 1), NumberArg(c, 2), NumberArg(c, 3)};
    return true;
  }
  if (n == "Stop") {
    a.kind = ActionKind::Stop;
    a.target = StringArg(c, 0, defaultTarget);
    return !a.target.empty() ||
           (errors.push_back("Stop: no target object selected"), false);
  }
  if (n == "SetVisible") {
    if (!need(2))
      return false;
    a.kind = ActionKind::SetVisible;
    a.target = StringArg(c, 0, defaultTarget);
    a.value = BoolArg(c, 1, true) ? 1.0f : 0.0f;
    return true;
  }
  if (n == "Dash") {
    if (!need(2))
      return false;
    a.kind = ActionKind::Dash;
    a.target = StringArg(c, 0, defaultTarget);
    a.value = NumberArg(c, 1, 15.0f);
    return true;
  }
  if (n == "Shoot") {
    // Shoot(shooter, projectileType, speed, useGravity)
    // The final boolean is independent of the shooter's own gravity setting.
    if (!need(4))
      return false;
    a.kind = ActionKind::Shoot;
    a.target = StringArg(c, 0, defaultTarget);
    a.other = StringArg(c, 1, "Sphere");
    a.value = NumberArg(c, 2, 25.0f);
    a.vector.x = BoolArg(c, 3, true) ? 1.0f : 0.0f;
    if (a.target.empty()) {
      errors.push_back("Shoot: no shooter object selected");
      return false;
    }
    if (a.other.empty())
      a.other = "Sphere";
    return true;
  }
  if (customNames.count(n)) {
    a.kind = ActionKind::Custom;
    a.text = n;
    for (const Arg &arg : c.args) {
      if (arg.type == Arg::Type::String)
        a.customStrings.push_back(arg.text);
      else if (arg.type == Arg::Type::Number)
        a.customNumbers.push_back(arg.number);
      else if (arg.type == Arg::Type::Boolean)
        a.customNumbers.push_back(arg.boolean ? 1.0f : 0.0f);
      else {
        errors.push_back(n + ": custom functions accept only string, boolean "
                             "and numeric arguments");
        return false;
      }
    }
    return true;
  }
  errors.push_back("Unknown function: " + n);
  return false;
}

bool BuildStatement(const Call &c, Event &event,
                    const std::string &defaultObject, Domain domain,
                    const std::unordered_set<std::string> &customNames,
                    std::vector<std::string> &errors) {
  event.domain = domain;
  if (c.name == "OnCollision") {
    if (c.args.size() != 2 && c.args.size() != 3) {
      errors.push_back("OnCollision expects (otherObject, action) or (objectA, "
                       "objectB, action)");
      return false;
    }
    Condition cond;
    cond.kind = ConditionKind::Collision;
    std::string actionDefault;
    const Arg *nested = nullptr;
    if (c.args.size() == 2) {
      cond.objectA = defaultObject;
      cond.objectB = StringArg(c, 0);
      actionDefault = cond.objectB;
      nested = &c.args[1];
    } else {
      cond.objectA = StringArg(c, 0);
      cond.objectB = StringArg(c, 1);
      actionDefault = cond.objectB;
      nested = &c.args[2];
    }
    if (cond.objectA.empty() || cond.objectB.empty() || !nested ||
        nested->type != Arg::Type::Call) {
      errors.push_back("OnCollision requires object names and a nested action");
      return false;
    }
    event.conditions.push_back(cond);
    Action action;
    if (!MakeAction(nested->nested->call, action, actionDefault, customNames,
                    errors))
      return false;
    event.actions.push_back(action);
    event.once = false;
    event.name = "Collision: " + cond.objectA + " / " + cond.objectB;
    return true;
  }
  if (c.name == "OnKey") {
    if (c.args.size() != 2 || !IsCallArg(c, 1)) {
      errors.push_back("OnKey expects (key, action)");
      return false;
    }
    Condition cond;
    cond.kind = ConditionKind::KeyHeld;
    cond.key = StringArg(c, 0, "W");
    event.conditions.push_back(cond);
    Action action;
    if (!MakeAction(c.args[1].nested->call, action, defaultObject, customNames,
                    errors))
      return false;
    event.actions.push_back(action);
    event.once = false;
    event.name = "Key: " + cond.key;
    return true;
  }
  if (c.name == "Every") {
    if (c.args.size() != 2 || !IsCallArg(c, 1)) {
      errors.push_back("Every expects (seconds, action)");
      return false;
    }
    Condition cond;
    cond.kind = ConditionKind::Every;
    cond.value = std::max(0.001f, NumberArg(c, 0, 1.0f));
    event.conditions.push_back(cond);
    Action action;
    if (!MakeAction(c.args[1].nested->call, action, defaultObject, customNames,
                    errors))
      return false;
    event.actions.push_back(action);
    event.once = false;
    event.name = "Every " + std::to_string(cond.value) + "s";
    return true;
  }
  if (c.name == "OnDistance") {
    if (c.args.size() != 4 || !IsCallArg(c, 3)) {
      errors.push_back(
          "OnDistance expects (objectA, objectB, distance, action)");
      return false;
    }
    Condition cond;
    cond.kind = ConditionKind::DistanceLess;
    cond.objectA = StringArg(c, 0);
    cond.objectB = StringArg(c, 1);
    cond.value = NumberArg(c, 2);
    event.conditions.push_back(cond);
    Action action;
    if (!MakeAction(c.args[3].nested->call, action, cond.objectA, customNames,
                    errors))
      return false;
    event.actions.push_back(action);
    event.once = false;
    event.name = "Distance: " + cond.objectA + " / " + cond.objectB;
    return true;
  }
  if (c.name == "OnRaycast") {
    if (c.args.size() != 4 || !IsCallArg(c, 3)) {
      errors.push_back(
          "OnRaycast expects (shooter, target, maxDistance, action)");
      return false;
    }
    Condition cond;
    cond.kind = ConditionKind::Raycast;
    cond.objectA = StringArg(c, 0);
    cond.objectB = StringArg(c, 1);
    cond.value = NumberArg(c, 2, 100.0f);
    if (cond.objectA.empty() || cond.objectB.empty()) {
      errors.push_back("OnRaycast requires shooter and target names");
      return false;
    }
    event.conditions.push_back(cond);
    Action action;
    if (!MakeAction(c.args[3].nested->call, action, cond.objectB, customNames,
                    errors))
      return false;
    event.actions.push_back(action);
    event.once = false;
    event.name = "Raycast: " + cond.objectA + " -> " + cond.objectB;
    return true;
  }
  if (c.name == "Wait") {
    if (c.args.size() != 2 || !IsCallArg(c, 1)) {
      errors.push_back("Wait expects (seconds, action)");
      return false;
    }
    Condition cond;
    cond.kind = ConditionKind::Delay;
    cond.value = std::max(0.0f, NumberArg(c, 0));
    event.conditions.push_back(cond);
    Action action;
    if (!MakeAction(c.args[1].nested->call, action, defaultObject, customNames,
                    errors))
      return false;
    event.actions.push_back(action);
    event.once = true;
    event.name = "Wait " + std::to_string(cond.value) + "s";
    return true;
  }
  Action action;
  if (!MakeAction(c, action, defaultObject, customNames, errors))
    return false;
  event.actions.push_back(action);
  event.once = true;
  event.name = c.name;
  return true;
}

void WriteEvent(std::ostream &out, const Event &e) {
  out << "EVENT " << std::quoted(e.name) << ' ' << static_cast<int>(e.domain)
      << ' ' << e.enabled << ' ' << e.useAnd << ' ' << e.once << ' '
      << e.conditions.size() << ' ' << e.actions.size() << ' '
      << e.subEvents.size() << '\n';
  for (const auto &c : e.conditions) {
    out << "C " << static_cast<int>(c.kind) << ' ' << std::quoted(c.objectA)
        << ' ' << std::quoted(c.objectB) << ' ' << std::quoted(c.key) << ' '
        << c.value << ' ' << c.duration << ' ' << static_cast<int>(c.selectorA)
        << ' ' << static_cast<int>(c.selectorB) << ' ' << std::quoted(c.tagA)
        << ' ' << std::quoted(c.tagB) << ' ' << c.colourA.r << ' '
        << c.colourA.g << ' ' << c.colourA.b << ' ' << c.colourB.r << ' '
        << c.colourB.g << ' ' << c.colourB.b << ' ' << c.colourTolerance
        << '\n';
  }
  for (const auto &a : e.actions) {
    out << "A " << static_cast<int>(a.kind) << ' ' << a.enabled << ' '
        << std::quoted(a.target) << ' ' << std::quoted(a.other) << ' '
        << std::quoted(a.text) << ' ' << a.vector.x << ' ' << a.vector.y << ' '
        << a.vector.z << ' ' << a.value << ' ' << a.customNumbers.size() << ' '
        << a.customStrings.size();
    for (float v : a.customNumbers)
      out << ' ' << v;
    for (const auto &v : a.customStrings)
      out << ' ' << std::quoted(v);
    out << '\n';
  }
  for (const auto &child : e.subEvents)
    WriteEvent(out, child);
  out << "END_EVENT\n";
}
bool ReadEvent(std::istream &in, Event &e, int version, int depth = 0) {
  if (depth > 16)
    return false;
  std::string tag;
  int domain = 0;
  size_t nc = 0, na = 0, ns = 0;
  if (!(in >> tag) || tag != "EVENT")
    return false;
  if (!(in >> std::quoted(e.name) >> domain >> e.enabled >> e.useAnd >>
        e.once >> nc >> na >> ns) ||
      nc > 128 || na > 128 || ns > 128)
    return false;
  e.domain = domain == 1 ? Domain::TwoD : Domain::ThreeD;
  for (size_t i = 0; i < nc; ++i) {
    Condition c;
    int kind = 0;
    if (!(in >> tag >> kind >> std::quoted(c.objectA) >>
          std::quoted(c.objectB) >> std::quoted(c.key) >> c.value) ||
        tag != "C" || kind < 0 ||
        kind > static_cast<int>(ConditionKind::TimedWindow))
      return false;
    c.kind = static_cast<ConditionKind>(kind);
    if (version >= 6 && !(in >> c.duration))
      return false;
    if (version >= 5) {
      int sa = 0, sb = 0;
      if (!(in >> sa >> sb >> std::quoted(c.tagA) >> std::quoted(c.tagB) >>
            c.colourA.r >> c.colourA.g >> c.colourA.b >> c.colourB.r >>
            c.colourB.g >> c.colourB.b >> c.colourTolerance) ||
          sa < 0 || sa > 2 || sb < 0 || sb > 2)
        return false;
      c.selectorA = static_cast<TargetSelector>(sa);
      c.selectorB = static_cast<TargetSelector>(sb);
    }
    e.conditions.push_back(c);
  }
  for (size_t i = 0; i < na; ++i) {
    Action a;
    int kind = 0;
    size_t numberCount = 0, stringCount = 0;
    if (!(in >> tag >> kind) || tag != "A")
      return false;
    if (version >= 4) {
      if (!(in >> a.enabled))
        return false;
    }
    if (!(in >> std::quoted(a.target) >> std::quoted(a.other) >>
          std::quoted(a.text) >> a.vector.x >> a.vector.y >> a.vector.z >>
          a.value >> numberCount >> stringCount) ||
        kind < 0 || kind > static_cast<int>(ActionKind::Shoot) ||
        numberCount > 128 || stringCount > 128)
      return false;
    a.kind = static_cast<ActionKind>(kind);
    a.customNumbers.resize(numberCount);
    a.customStrings.resize(stringCount);
    for (float &v : a.customNumbers)
      if (!(in >> v))
        return false;
    for (auto &v : a.customStrings)
      if (!(in >> std::quoted(v)))
        return false;
    e.actions.push_back(std::move(a));
  }
  for (size_t i = 0; i < ns; ++i) {
    Event child;
    if (!ReadEvent(in, child, version, depth + 1))
      return false;
    e.subEvents.push_back(std::move(child));
  }
  return bool(in >> tag) && tag == "END_EVENT";
}

} // namespace FoundationBehaviourDetail
using namespace FoundationBehaviourDetail;
void Runtime::RegisterFunction(const std::string &name,
                               CustomFunction callback) {
  if (name.empty() || !callback)
    return;
  customFunctions[name] = std::move(callback);
  if (std::find(functionNames.begin(), functionNames.end(), name) ==
      functionNames.end())
    functionNames.push_back(name);
}

bool Runtime::CompileScript(const std::string &source,
                            const std::string &defaultObject, Domain domain) {
  std::vector<Call> calls;
  std::vector<std::string> parseErrors;
  Parser parser(source);
  std::unordered_set<std::string> customNames;
  for (const auto &entry : customFunctions)
    customNames.insert(entry.first);
  if (!parser.Parse(calls, parseErrors)) {
    errors = std::move(parseErrors);
    return false;
  }
  std::vector<Event> compiled;
  for (const Call &c : calls) {
    Event e;
    if (!BuildStatement(c, e, defaultObject, domain, customNames, parseErrors))
      continue;
    compiled.push_back(std::move(e));
  }
  errors = std::move(parseErrors);
  if (!errors.empty())
    return false;
  scriptSource = source;
  scriptDefaultObject = defaultObject;
  scriptDomain = domain;
  scriptEvents = std::move(compiled);
  ResetPlayState();
  return true;
}

void Runtime::LogOnce(const Host &host, const std::string &key,
                      const std::string &message) {
  if (reported.insert(key).second && host.log)
    host.log(message);
}

bool Runtime::Evaluate(const Event &e, const Host &h, float dt,
                       const std::string &key) {
  if (e.conditions.empty())
    return true;
  bool result = e.useAnd;
  for (size_t conditionIndex = 0; conditionIndex < e.conditions.size();
       ++conditionIndex) {
    const Condition &c = e.conditions[conditionIndex];
    const std::string conditionKey =
        key + ":condition:" + std::to_string(conditionIndex);
    bool pass = false;
    switch (c.kind) {
    case ConditionKind::Always:
      pass = true;
      break;
    case ConditionKind::KeyHeld:
      pass = h.keyHeld && h.keyHeld(c.key);
      break;
    case ConditionKind::Collision: {
      std::vector<std::string> left, right;
      if (h.findTargets) {
        left = h.findTargets(e.domain, c.selectorA,
                             c.selectorA == TargetSelector::Tag ? c.tagA
                                                                : c.objectA,
                             c.colourA, c.colourTolerance);
        right = h.findTargets(e.domain, c.selectorB,
                              c.selectorB == TargetSelector::Tag ? c.tagB
                                                                 : c.objectB,
                              c.colourB, c.colourTolerance);
      } else {
        left = {c.objectA};
        right = {c.objectB};
      }
      for (const auto &a : left) {
        for (const auto &b : right) {
          if (a == b)
            continue;
          bool hit = false;
          if (h.isTouching && h.isTouching(e.domain, a, b, hit) && hit) {
            pass = true;
            break;
          }
        }
        if (pass)
          break;
      }
      break;
    }
    case ConditionKind::DistanceLess: {
      float d = 0;
      pass = h.distance && h.distance(e.domain, c.objectA, c.objectB, d) &&
             d < c.value;
      break;
    }
    case ConditionKind::Every: {
      float &t = elapsed[conditionKey];
      t += std::max(0.0f, dt);
      float interval = std::max(0.001f, c.value);
      if (t >= interval) {
        t = std::fmod(t, interval);
        pass = true;
      }
      break;
    }
    case ConditionKind::Delay: {
      float &t = elapsed[conditionKey];
      t += std::max(0.0f, dt);
      pass = t >= std::max(0.0f, c.value);
      break;
    }
    case ConditionKind::TimedWindow: {
      float &t = elapsed[conditionKey];
      t += std::max(0.0f, dt);
      const float begin = std::max(0.0f, c.value);
      const float end = begin + std::max(0.0f, c.duration);
      pass = t >= begin && t < end;
      break;
    }
    case ConditionKind::Raycast: {
      std::vector<std::string> targets;
      if (h.findTargets)
        targets = h.findTargets(e.domain, c.selectorB,
                                c.selectorB == TargetSelector::Tag ? c.tagB
                                                                   : c.objectB,
                                c.colourB, c.colourTolerance);
      else
        targets = {c.objectB};
      for (const auto &target : targets) {
        bool hit = false;
        if (h.raycast && h.raycast(e.domain, c.objectA, target, c.value, hit) &&
            hit) {
          pass = true;
          break;
        }
      }
      break;
    }
    }
    if (e.useAnd) {
      result = result && pass;
      if (!result)
        break;
    } else {
      result = result || pass;
      if (result)
        break;
    }
  }
  return result;
}

void Runtime::RunAction(const Action &a, Domain d, const Host &h, float dt,
                        const std::string &key) {
  if (!a.enabled)
    return;
  auto missing = [&](const std::string &name) {
    LogOnce(h, key + ":" + name, "Logic: object not found: " + name);
  };
  glm::vec3 p(0), r(0);
  switch (a.kind) {
  case ActionKind::Move:
    if (h.getPosition && h.setPosition && h.getPosition(d, a.target, p))
      h.setPosition(d, a.target, p + a.vector);
    else
      missing(a.target);
    break;
  case ActionKind::MoveTo:
  case ActionKind::SetPosition:
    if (h.setPosition && h.setPosition(d, a.target, a.vector)) {
    } else
      missing(a.target);
    break;
  case ActionKind::MoveForward:
    if (!h.getPosition || !h.getRotation || !h.setPosition ||
        !h.getPosition(d, a.target, p) || !h.getRotation(d, a.target, r)) {
      missing(a.target);
      break;
    }
    if (d == Domain::TwoD) {
      float angle = glm::radians(r.z);
      p += glm::vec3(std::cos(angle), std::sin(angle), 0.0f) * (a.value * dt);
    } else {
      float yaw = glm::radians(r.y);
      p += glm::vec3(-std::sin(yaw), 0.0f, -std::cos(yaw)) * (a.value * dt);
    }
    h.setPosition(d, a.target, p);
    break;
  case ActionKind::LookAt:
    if (!h.getPosition || !h.setRotation || !h.getPosition(d, a.target, p) ||
        !h.getPosition(d, a.other, r)) {
      missing(a.target + " / " + a.other);
      break;
    }
    {
      glm::vec3 dir = r - p;
      if (d == Domain::TwoD) {
        glm::vec3 rot(0);
        rot.z = glm::degrees(std::atan2(dir.y, dir.x));
        h.setRotation(d, a.target, rot);
      } else {
        float flat = std::sqrt(dir.x * dir.x + dir.z * dir.z);
        glm::vec3 rot(0);
        rot.y = glm::degrees(std::atan2(-dir.x, -dir.z));
        rot.x = -glm::degrees(std::atan2(dir.y, std::max(flat, 1e-6f)));
        h.setRotation(d, a.target, rot);
      }
    }
    break;
  case ActionKind::Rotate:
    if (h.getRotation && h.setRotation && h.getRotation(d, a.target, r))
      h.setRotation(d, a.target, r + a.vector * dt);
    else
      missing(a.target);
    break;
  case ActionKind::FollowObject:
    if (h.getPosition && h.setPosition && h.getPosition(d, a.target, p) &&
        h.getPosition(d, a.other, r)) {
      float t = std::clamp(a.value * dt, 0.0f, 1.0f);
      h.setPosition(d, a.target, glm::mix(p, r, t));
    } else
      missing(a.target + " / " + a.other);
    break;
  case ActionKind::ApplyForce:
    if (!h.applyForce || !h.applyForce(d, a.target, a.vector, dt))
      missing(a.target);
    break;
  case ActionKind::SetVelocity:
    if (!h.setVelocity || !h.setVelocity(d, a.target, a.vector))
      missing(a.target);
    break;
  case ActionKind::SetRotation:
    if (!h.setRotation || !h.setRotation(d, a.target, a.vector))
      missing(a.target);
    break;
  case ActionKind::SetScale:
    if (!h.setScale || !h.setScale(d, a.target, a.vector))
      missing(a.target);
    break;
  case ActionKind::SpawnObject:
    if (!h.spawn || !h.spawn(d, a.text, a.target))
      LogOnce(h, key + ":spawn", "Logic: could not spawn " + a.text);
    break;
  case ActionKind::DestroyObject:
    if (!h.destroy || !h.destroy(d, a.target, a.other))
      missing(a.target);
    break;
  case ActionKind::PlayTone:
    if (h.playTone)
      h.playTone(a.value, std::max(0.01f, a.vector.x));
    break;
  case ActionKind::SetVariable:
    variables[a.target] = a.value;
    break;
  case ActionKind::AddVariable:
    variables[a.target] += a.value;
    break;
  case ActionKind::Jump:
    if (!h.jump || !h.jump(d, a.target, a.value))
      LogOnce(
          h, key + ":jump",
          "Logic: jump failed (object must have physics and be grounded): " +
              a.target);
    break;
  case ActionKind::SetGravity:
    if (!h.setGravity || !h.setGravity(d, a.target, a.value > 0.5f))
      missing(a.target);
    break;
  case ActionKind::Teleport:
    if (!h.setPosition || !h.setPosition(d, a.target, a.vector))
      missing(a.target);
    break;
  case ActionKind::Stop:
    if (!h.setVelocity || !h.setVelocity(d, a.target, glm::vec3(0.0f)))
      missing(a.target);
    break;
  case ActionKind::SetVisible:
    if (!h.setVisible || !h.setVisible(d, a.target, a.value > 0.5f))
      missing(a.target);
    break;
  case ActionKind::LegacyDisabled:
    LogOnce(h, key + ":deprecated-action",
            "Logic: this saved action is no longer supported");
    break;
  case ActionKind::Shoot:
    if (!h.shoot || !h.shoot(d, a.target, a.other, a.value, a.vector.x > 0.5f))
      LogOnce(h, key + ":shoot",
              "Logic: could not create projectile for " + a.target);
    break;
  case ActionKind::Dash:
    if (!h.dash || !h.dash(d, a.target, a.value))
      missing(a.target);
    break;
  case ActionKind::Custom: {
    auto it = customFunctions.find(a.text);
    if (it == customFunctions.end())
      LogOnce(h, key + ":custom",
              "Logic: custom function is no longer registered: " + a.text);
    else {
      std::string error;
      if (!it->second(a, d, h, dt, error) && !error.empty())
        LogOnce(h, key + ":custom-error", error);
    }
    break;
  }
  }
}

void Runtime::RunEvent(const Event &e, const Host &h, float dt,
                       const std::string &key) {
  if (!e.enabled)
    return;
  if (!Evaluate(e, h, dt, key))
    return;
  if (e.once && firedOnce.count(key))
    return;
  for (const Action &a : e.actions)
    RunAction(a, e.domain, h, dt, key);
  if (e.once)
    firedOnce.insert(key);
  for (size_t i = 0; i < e.subEvents.size(); ++i)
    RunEvent(e.subEvents[i], h, dt, key + "/" + std::to_string(i));
}

void Runtime::Tick(const Host &h, float dt) {
  dt = std::clamp(dt, 0.0f, 0.1f);
  for (size_t i = 0; i < visualEvents.size(); ++i)
    RunEvent(visualEvents[i], h, dt, "V" + std::to_string(i));
  for (size_t i = 0; i < scriptEvents.size(); ++i)
    RunEvent(scriptEvents[i], h, dt, "S" + std::to_string(i));
}

void Runtime::ResetPlayState() {
  elapsed.clear();
  firedOnce.clear();
  reported.clear();
  variables.clear();
}

bool Runtime::Save(const std::string &path, std::string &error) const {
  std::ofstream out(path, std::ios::trunc);
  if (!out) {
    error = "Cannot write logic file: " + path;
    return false;
  }
  out << "MYENGINE_LOGIC 6\n"
      << std::quoted(scriptSource) << ' ' << static_cast<int>(scriptDomain)
      << ' ' << std::quoted(scriptDefaultObject) << '\n'
      << visualEvents.size() << '\n';
  for (const auto &e : visualEvents)
    WriteEvent(out, e);
  if (!out) {
    error = "Failed while writing logic file";
    return false;
  }
  return true;
}

bool Runtime::Load(const std::string &path, const std::string &defaultObject,
                   Domain domain, std::string &error) {
  (void)domain; // The saved script domain takes precedence.
  std::ifstream in(path);
  if (!in) {
    error = "Logic file not found: " + path;
    return false;
  }
  std::string magic;
  int version = 0;
  size_t count = 0;
  std::string source, savedDefaultObject;
  int savedDomain = 0;
  if (!(in >> magic >> version) || magic != "MYENGINE_LOGIC" ||
      (version != 3 && version != 4 && version != 5 && version != 6) ||
      !(in >> std::quoted(source) >> savedDomain >>
        std::quoted(savedDefaultObject)) ||
      savedDomain < 0 || savedDomain > 1 || !(in >> count) || count > 10000) {
    error = "Invalid logic file header";
    return false;
  }
  std::vector<Event> loaded;
  loaded.reserve(count);
  for (size_t i = 0; i < count; ++i) {
    Event e;
    if (!ReadEvent(in, e, version)) {
      error = "Malformed event at index " + std::to_string(i);
      return false;
    }
    loaded.push_back(std::move(e));
  }
  auto old = visualEvents;
  visualEvents = std::move(loaded);
  const Domain loadedDomain = savedDomain == 1 ? Domain::TwoD : Domain::ThreeD;
  const std::string loadedDefault =
      savedDefaultObject.empty() ? defaultObject : savedDefaultObject;
  if (!CompileScript(source, loadedDefault, loadedDomain)) {
    visualEvents = std::move(old);
    error = "Script compile failed while loading";
    return false;
  }
  error.clear();
  return true;
}

} // namespace MyLogic

// ===== ORIGINAL FILE: 2d.cpp =====

namespace Engine2D {
namespace Foundation2DDetail {
float cameraZoom = 1.0f;
glm::vec2 pan{0, 0};
bool dragging = false;
float dashRemaining = 0.0f, dashCooldownRemaining = 0.0f;
std::vector<glm::vec2> terrainPoints2D;
float terrainStep2D = 28.0f, terrainRange2D = 18.0f, terrainStartY2D = 145.0f;
unsigned terrainSeed2D = 1337u;
static float TerrainYAt2D(float x) {
  if (terrainPoints2D.size() < 2 || x < terrainPoints2D.front().x ||
      x > terrainPoints2D.back().x)
    return std::numeric_limits<float>::infinity();
  auto it = std::lower_bound(
      terrainPoints2D.begin(), terrainPoints2D.end(), x,
      [](const glm::vec2 &point, float value) { return point.x < value; });
  if (it == terrainPoints2D.begin())
    return it->y;
  if (it == terrainPoints2D.end())
    return terrainPoints2D.back().y;
  const glm::vec2 &b = *it;
  const glm::vec2 &a = *(it - 1);
  const float t = (x - a.x) / std::max(b.x - a.x, 0.0001f);
  return glm::mix(a.y, b.y, t);
}
static void GenerateTerrain2D() {
  terrainPoints2D.clear();
  std::mt19937 rng(terrainSeed2D++);
  std::uniform_real_distribution<float> offset(-terrainRange2D, terrainRange2D);
  float y = terrainStartY2D;
  constexpr float left = -3200.0f, right = 3200.0f;
  const float step = std::clamp(terrainStep2D, 8.0f, 128.0f);
  for (float x = left; x <= right + step * 0.5f; x += step) {
    // User's neighbour rule: each new height is random around the previous y.
    y = std::clamp(y + offset(rng), terrainStartY2D - 600.0f,
                   terrainStartY2D + 600.0f);
    terrainPoints2D.emplace_back(x, y);
  }
}
static bool Key(const std::string &name) {
  SDL_Scancode c = SDL_GetScancodeFromName(name.c_str());
  const bool *k = SDL_GetKeyboardState(nullptr);
  return c != SDL_SCANCODE_UNKNOWN && k && k[c];
}
static void UpdateTrails(Studio &s, float dt) {
  for (auto &t : s.trails) {
    for (auto &p : t.points)
      p.age += dt;
    if (t.settings.mode == TrailMode::Temporary && !t.points.empty() &&
        t.points.front().age > t.settings.lifetime)
      t.active = false;
    if (t.settings.mode == TrailMode::Retractable && t.retracting &&
        t.points.size() >= 2) {
      auto &a = t.points[t.points.size() - 2].position;
      auto &b = t.points.back().position;
      glm::vec3 delta = b - a;
      float len = glm::length(delta);
      float step = std::max(0.0f, t.settings.retractSpeed) * dt;
      if (len <= step + 0.001f)
        t.points.pop_back();
      else
        b -= delta / len * step;
      if (t.points.size() < 2)
        t.active = false;
    }
    if (t.settings.maximumLength > 0.0f && t.points.size() >= 2) {
      float total = 0.0f;
      for (size_t i = 1; i < t.points.size(); ++i)
        total += glm::length(t.points[i].position - t.points[i - 1].position);
      while (total > t.settings.maximumLength && t.points.size() > 2) {
        total -= glm::length(t.points[1].position - t.points[0].position);
        t.points.erase(t.points.begin());
      }
    }
  }
  s.trails.erase(
      std::remove_if(s.trails.begin(), s.trails.end(),
                     [](const TrailInstance &t) { return !t.active; }),
      s.trails.end());
}
glm::vec2 dragOffset{0, 0};
ImVec2 canvasMin{0, 0}, canvasSize{1, 1};

ImVec2 ToScreen(glm::vec2 p) {
  return {canvasMin.x + canvasSize.x * 0.5f + (p.x + pan.x) * cameraZoom,
          canvasMin.y + canvasSize.y * 0.5f + (p.y + pan.y) * cameraZoom};
}
glm::vec2 ToWorld(ImVec2 p) {
  return {(p.x - canvasMin.x - canvasSize.x * 0.5f) / cameraZoom - pan.x,
          (p.y - canvasMin.y - canvasSize.y * 0.5f) / cameraZoom - pan.y};
}
bool Hit(const Sprite &s, glm::vec2 p) {
  const glm::vec2 d = p - s.position;
  const float c = std::cos(-s.angle), sn = std::sin(-s.angle);
  const glm::vec2 local{d.x * c - d.y * sn, d.x * sn + d.y * c};
  return std::abs(local.x) <= s.size.x * 0.5f &&
         std::abs(local.y) <= s.size.y * 0.5f;
}
void Corners(const Sprite &s, ImVec2 out[4]) {
  glm::vec2 half = s.size * 0.5f;
  glm::vec2 local[4] = {{-half.x, -half.y},
                        {half.x, -half.y},
                        {half.x, half.y},
                        {-half.x, half.y}};
  const float c = std::cos(s.angle), sn = std::sin(s.angle);
  for (int i = 0; i < 4; i++)
    out[i] = ToScreen(s.position + glm::vec2(local[i].x * c - local[i].y * sn,
                                             local[i].x * sn + local[i].y * c));
}
} // namespace Foundation2DDetail
using namespace Foundation2DDetail;

bool Init(Studio &s) {
  Sprite p;
  p.name = "Player";
  p.position = {-100, -80};
  p.physics = true;
  p.size = {85, 85};
  s.sprites.push_back(p);
  Sprite ground;
  ground.name = "Ground";
  ground.position = {0, 190};
  ground.size = {680, 40};
  ground.fixed = true;
  ground.color = {0.4f, 0.43f, 0.5f, 1};
  s.sprites.push_back(ground);
  s.selected2D = 0;
  return true;
}
void Event(Studio &, const SDL_Event &) {}
void Update(Studio &s, float dt) {
  const float step = std::min(dt, 0.033f);
  UpdateTrails(s, step);
  // Animated image assets preview in the editor and continue during Play mode.
  for (auto &sprite : s.sprites) {
    if (!sprite.gifPlaying || sprite.gifFrames.size() < 2)
      continue;
    sprite.gifElapsed += step;
    int safety = 0;
    while (safety++ < 64 && sprite.gifFrame < sprite.gifFrameDurations.size() &&
           sprite.gifElapsed >=
               std::max(0.02f, sprite.gifFrameDurations[sprite.gifFrame])) {
      sprite.gifElapsed -=
          std::max(0.02f, sprite.gifFrameDurations[sprite.gifFrame]);
      if (sprite.gifFrame + 1 < sprite.gifFrames.size())
        ++sprite.gifFrame;
      else if (sprite.gifLoop)
        sprite.gifFrame = 0;
      else {
        sprite.gifPlaying = false;
        break;
      }
      sprite.texture = sprite.gifFrames[sprite.gifFrame];
    }
  }
  if (!s.playing)
    return;
  if (s.selected2D >= 0 && s.selected2D < (int)s.sprites.size()) {
    Sprite &player = s.sprites[s.selected2D];
    MovementSettings &m = player.movement;
    if (m.enabled && player.physics && !player.fixed) {
      glm::vec2 input(0);
      if (m.movementEnabled) {
        if (Key(m.leftKey))
          input.x -= 1;
        if (Key(m.rightKey))
          input.x += 1;
        if (Key(m.forwardKey))
          input.y -= 1;
        if (Key(m.backwardKey))
          input.y += 1;
      }
      if (glm::length(input) > 0.001f)
        input = glm::normalize(input);
      const glm::vec2 desired = input * m.speed * 60.0f;
      const float rate =
          glm::length(input) > 0 ? m.acceleration : m.deceleration;
      const float blend = std::clamp(rate * step, 0.0f, 1.0f);
      if (m.allowAirControl || IsGrounded(s, player.name))
        player.velocity.x += (desired.x - player.velocity.x) * blend;
      if (m.jumpEnabled && Key(m.jumpKey) && IsGrounded(s, player.name))
        player.velocity.y = -m.jumpForce * 60.0f;
      if (dashCooldownRemaining > 0)
        dashCooldownRemaining = std::max(0.0f, dashCooldownRemaining - step);
      if (m.dashEnabled && Key(m.dashKey) && dashCooldownRemaining <= 0 &&
          dashRemaining <= 0 && glm::length(input) > 0.01f) {
        player.velocity = input * m.dashSpeed * 60.0f;
        dashRemaining = m.dashDuration;
        dashCooldownRemaining = m.dashCooldown;
      }
      if (dashRemaining > 0)
        dashRemaining = std::max(0.0f, dashRemaining - step);
    }
  }
  for (auto &a : s.sprites) {
    if (a.visible)
      for (auto &behaviour : a.behaviours)
        TickBehaviour2D(behaviour, a, s.sprites, step);
    if (!a.physics || a.fixed)
      continue;
    if ((s.gravity && a.gravityScale > 0.0f) || a.gravityEnabled)
      a.velocity.y += 750.0f * step * std::max(0.0f, a.gravityScale);
    a.position += a.velocity * step;
    // Heightfield collision for the generated 2D terrain.
    const float terrainY = TerrainYAt2D(a.position.x);
    const float previousBottom =
        a.position.y - a.velocity.y * step + a.size.y * .5f;
    const float currentBottom = a.position.y + a.size.y * .5f;
    if (std::isfinite(terrainY) && a.velocity.y >= 0.0f &&
        previousBottom <= terrainY + 2.0f && currentBottom >= terrainY) {
      a.position.y = terrainY - a.size.y * .5f;
      a.velocity.y = 0.0f;
    }
    // AABB ground collision (axis-aligned rectangles).
    for (const auto &b : s.sprites) {
      if (&a == &b || !b.fixed)
        continue;
      float left = b.position.x - b.size.x * 0.5f;
      float right = b.position.x + b.size.x * 0.5f;
      float top = b.position.y - b.size.y * 0.5f;
      float bottomA = a.position.y + a.size.y * 0.5f;
      if (a.position.x + a.size.x * 0.5f > left &&
          a.position.x - a.size.x * 0.5f < right && bottomA >= top &&
          bottomA <=
              top + std::max(24.0f, std::abs(a.velocity.y * step) + 8.0f) &&
          a.velocity.y >= 0) {
        a.position.y = top - a.size.y * 0.5f;
        a.velocity.y = 0;
      }
    }
  }
}
void Draw(Studio &s) {
  ImGui::Begin("Scene");
  ImGui::TextColored(ImVec4(0.36f, 0.86f, 0.78f, 1.0f), "2D CANVAS");
  ImGui::SameLine();
  ImGui::TextDisabled("Design and arrange sprites");
  ImGui::Separator();
  if (ImGui::Button("+ Rectangle")) {
    Sprite o;
    o.name = "Rectangle " + std::to_string(s.sprites.size() + 1);
    s.sprites.push_back(o);
    s.selected2D = (int)s.sprites.size() - 1;
  }
  ImGui::SameLine();
  if (ImGui::Button(terrainPoints2D.empty() ? "Generate 2D terrain"
                                            : "Regenerate 2D terrain"))
    GenerateTerrain2D();
  ImGui::SameLine();
  if (ImGui::Button("Clear terrain"))
    terrainPoints2D.clear();
  ImGui::SameLine();
  ImGui::SliderFloat("Zoom", &cameraZoom, 0.2f, 3.0f, "%.1fx");
  if (ImGui::TreeNode("2D terrain settings")) {
    ImGui::DragFloat("Height change range", &terrainRange2D, 1.0f, 0.0f,
                     100.0f);
    ImGui::DragFloat("Point spacing", &terrainStep2D, 1.0f, 8.0f, 128.0f);
    ImGui::DragFloat("Starting height", &terrainStartY2D, 1.0f, -500.0f,
                     500.0f);
    ImGui::InputScalar("Seed", ImGuiDataType_U32, &terrainSeed2D);
    ImGui::Text("Terrain points: %zu", terrainPoints2D.size());
    ImGui::TreePop();
  }
  ImGui::SameLine();
  if (ImGui::Button("Center"))
    pan = {0, 0};
  ImGui::Separator();
  canvasMin = ImGui::GetCursorScreenPos();
  canvasSize = ImGui::GetContentRegionAvail();
  canvasSize.x = std::max(canvasSize.x, 40.0f);
  canvasSize.y = std::max(canvasSize.y, 40.0f);
  ImGui::InvisibleButton("##2d_canvas", canvasSize,
                         ImGuiButtonFlags_MouseButtonLeft |
                             ImGuiButtonFlags_MouseButtonMiddle);
  ImDrawList *draw = ImGui::GetWindowDrawList();
  draw->PushClipRect(canvasMin,
                     {canvasMin.x + canvasSize.x, canvasMin.y + canvasSize.y},
                     true);
  draw->AddRectFilled(canvasMin,
                      {canvasMin.x + canvasSize.x, canvasMin.y + canvasSize.y},
                      IM_COL32(24, 27, 35, 255));
  const float grid = 50 * cameraZoom;
  if (grid > 5) {
    float sx = std::fmod(canvasMin.x + canvasSize.x * 0.5f +
                             pan.x * cameraZoom - canvasMin.x,
                         grid);
    float sy = std::fmod(canvasMin.y + canvasSize.y * 0.5f +
                             pan.y * cameraZoom - canvasMin.y,
                         grid);
    for (float x = sx; x < canvasSize.x; x += grid)
      draw->AddLine({canvasMin.x + x, canvasMin.y},
                    {canvasMin.x + x, canvasMin.y + canvasSize.y},
                    IM_COL32(43, 47, 56, 255));
    for (float y = sy; y < canvasSize.y; y += grid)
      draw->AddLine({canvasMin.x, canvasMin.y + y},
                    {canvasMin.x + canvasSize.x, canvasMin.y + y},
                    IM_COL32(43, 47, 56, 255));
  }
  if (terrainPoints2D.size() >= 2) {
    const float bottomWorld =
        ToWorld(ImVec2(canvasMin.x, canvasMin.y + canvasSize.y)).y + 5000.0f;
    for (size_t i = 1; i < terrainPoints2D.size(); ++i) {
      const glm::vec2 &a = terrainPoints2D[i - 1];
      const glm::vec2 &b = terrainPoints2D[i];
      ImVec2 p0 = ToScreen(a), p1 = ToScreen(b);
      ImVec2 q1 = ToScreen({b.x, bottomWorld}),
             q0 = ToScreen({a.x, bottomWorld});
      draw->AddQuadFilled(p0, p1, q1, q0, IM_COL32(66, 112, 66, 255));
      draw->AddLine(p0, p1, IM_COL32(145, 190, 112, 255), 3.0f);
    }
  }
  for (size_t i = 0; i < s.sprites.size(); i++) {
    const Sprite &ob = s.sprites[i];
    if (!ob.visible)
      continue;
    ImVec2 v[4];
    Corners(ob, v);
    if (ob.texture) {
      draw->AddImageQuad((ImTextureID)(intptr_t)ob.texture, v[0], v[1], v[2],
                         v[3]);
    } else {
      ImU32 col = ImGui::ColorConvertFloat4ToU32(ob.color);
      draw->AddQuadFilled(v[0], v[1], v[2], v[3], col);
    }
    draw->AddQuad(v[0], v[1], v[2], v[3],
                  i == (size_t)s.selected2D ? IM_COL32(255, 199, 42, 255)
                                            : IM_COL32(110, 130, 150, 150),
                  i == (size_t)s.selected2D ? 2.5f : 1.0f);
  }
  for (const auto &trail : s.trails) {
    if (!trail.active || trail.points.size() < 2)
      continue;
    for (size_t i = 1; i < trail.points.size(); ++i) {
      ImVec2 a = ToScreen(glm::vec2(trail.points[i - 1].position));
      ImVec2 b = ToScreen(glm::vec2(trail.points[i].position));
      const float f = (float)i / (float)trail.points.size();
      ImU32 c = ImGui::ColorConvertFloat4ToU32(ImVec4(
          trail.settings.startColor.r +
              (trail.settings.endColor.r - trail.settings.startColor.r) * f,
          trail.settings.startColor.g +
              (trail.settings.endColor.g - trail.settings.startColor.g) * f,
          trail.settings.startColor.b +
              (trail.settings.endColor.b - trail.settings.startColor.b) * f,
          trail.settings.startColor.a +
              (trail.settings.endColor.a - trail.settings.startColor.a) * f));
      draw->AddLine(a, b, c,
                    std::max(1.0f, trail.settings.width * cameraZoom * 8.0f));
    }
  }
  draw->PopClipRect();
  ImGuiIO &io = ImGui::GetIO();
  bool hovered = ImGui::IsItemHovered();
  if (hovered && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
    glm::vec2 p = ToWorld(io.MousePos);
    s.selected2D = -1;
    for (int i = (int)s.sprites.size() - 1; i >= 0; i--)
      if (Hit(s.sprites[i], p)) {
        s.selected2D = i;
        dragOffset = s.sprites[i].position - p;
        break;
      }
    dragging = s.selected2D >= 0 && !s.playing;
  }
  if (!ImGui::IsMouseDown(ImGuiMouseButton_Left))
    dragging = false;
  if (dragging && s.selected2D >= 0 && s.selected2D < (int)s.sprites.size())
    s.sprites[s.selected2D].position = ToWorld(io.MousePos) + dragOffset;
  if (hovered && ImGui::IsMouseDragging(ImGuiMouseButton_Middle)) {
    pan.x += io.MouseDelta.x / cameraZoom;
    pan.y += io.MouseDelta.y / cameraZoom;
  }
  ImGui::End();
}
static void DrawMovementControls(MovementSettings &m) {
  ImGui::Checkbox("Enable controls for this object", &m.enabled);
  ImGui::BeginDisabled(!m.enabled);
  ImGui::Checkbox("WASD movement", &m.movementEnabled);
  ImGui::Checkbox("Space jump", &m.jumpEnabled);
  ImGui::Checkbox("Left Shift dash", &m.dashEnabled);
  ImGui::Separator();
  char f[32], b[32], l[32], r[32], j[32], d[32];
  std::snprintf(f, 32, "%s", m.forwardKey.c_str());
  std::snprintf(b, 32, "%s", m.backwardKey.c_str());
  std::snprintf(l, 32, "%s", m.leftKey.c_str());
  std::snprintf(r, 32, "%s", m.rightKey.c_str());
  std::snprintf(j, 32, "%s", m.jumpKey.c_str());
  std::snprintf(d, 32, "%s", m.dashKey.c_str());
  if (ImGui::InputText("Forward", f, 32))
    m.forwardKey = f;
  if (ImGui::InputText("Back", b, 32))
    m.backwardKey = b;
  if (ImGui::InputText("Left", l, 32))
    m.leftKey = l;
  if (ImGui::InputText("Right", r, 32))
    m.rightKey = r;
  if (ImGui::InputText("Jump", j, 32))
    m.jumpKey = j;
  if (ImGui::InputText("Dash", d, 32))
    m.dashKey = d;
  ImGui::DragFloat("Speed", &m.speed, .1f, .1f, 100);
  ImGui::DragFloat("Dash speed", &m.dashSpeed, .1f, 0, 200);
  ImGui::DragFloat("Dash duration", &m.dashDuration, .01f, 0, 5);
  ImGui::DragFloat("Dash cooldown", &m.dashCooldown, .01f, 0, 30);
  ImGui::EndDisabled();
}

void Inspector(Studio &s) {
  if (s.selected2D < 0 || s.selected2D >= (int)s.sprites.size()) {
    ImGui::TextDisabled("Select a 2D object");
    return;
  }
  Sprite &a = s.sprites[s.selected2D];
  char name[128];
  std::snprintf(name, sizeof(name), "%s", a.name.c_str());
  if (ImGui::InputText("Name", name, sizeof(name)))
    a.name = name;
  ImGui::DragFloat2("Position", &a.position.x, 1.0f);
  ImGui::DragFloat2("Size", &a.size.x, 1.0f, 1.0f, 4000.0f);
  ImGui::SliderAngle("Rotation", &a.angle);
  ImGui::ColorEdit4("Color", &a.color.x);
  ImGui::Checkbox("Physics", &a.physics);
  ImGui::Checkbox("Static", &a.fixed);
  ImGui::DragFloat2("Velocity", &a.velocity.x, 1.0f);
  if (!a.texturePath.empty())
    ImGui::TextWrapped("Texture: %s", a.texturePath.c_str());
  if (!a.gifFrames.empty()) {
    ImGui::SeparatorText("GIF Animation");
    ImGui::Text("Frames: %zu | Current: %zu", a.gifFrames.size(),
                a.gifFrame + 1);
    ImGui::Checkbox("Play GIF", &a.gifPlaying);
    ImGui::SameLine();
    ImGui::Checkbox("Loop", &a.gifLoop);
    if (ImGui::Button("Restart GIF")) {
      a.gifFrame = 0;
      a.gifElapsed = 0.0f;
      a.gifPlaying = true;
      a.texture = a.gifFrames.front();
    }
  }
  if (ImGui::CollapsingHeader("Tags", ImGuiTreeNodeFlags_DefaultOpen)) {
    static char tag[96] = "";
    ImGui::InputText("New tag", tag, sizeof(tag));
    ImGui::SameLine();
    if (ImGui::Button("Add tag") && tag[0]) {
      a.tags.Add(tag);
      tag[0] = 0;
    }
    for (auto it = a.tags.values.begin(); it != a.tags.values.end();) {
      ImGui::PushID(it->c_str());
      ImGui::TextUnformatted(it->c_str());
      ImGui::SameLine();
      if (ImGui::SmallButton("x"))
        it = a.tags.values.erase(it);
      else
        ++it;
      ImGui::PopID();
    }
  }
  if (ImGui::CollapsingHeader("Movement Controls",
                              ImGuiTreeNodeFlags_DefaultOpen)) {
    DrawMovementControls(a.movement);
    ImGui::DragFloat("Acceleration", &a.movement.acceleration, .5f, 0, 100);
    ImGui::DragFloat("Deceleration", &a.movement.deceleration, .5f, 0, 100);
    ImGui::DragFloat("Jump force", &a.movement.jumpForce, .1f, 0, 100);
  }
  if (ImGui::CollapsingHeader("Raycast Trail Settings")) {
    if (s.trails.empty()) {
      if (ImGui::Button("Create editable trail")) {
        TrailInstance t;
        t.owner = a.name;
        t.points.push_back({glm::vec3(a.position, 0), 0});
        t.points.push_back({glm::vec3(a.position + glm::vec2(30, 0), 0), 0});
        s.trails.push_back(t);
      }
    } else {
      auto &t = s.trails.back();
      int mode = (int)t.settings.mode;
      const char *modes[] = {"Temporary", "Permanent", "Retractable",
                             "Interactive"};
      if (ImGui::Combo("Mode", &mode, modes, 4))
        t.settings.mode = (TrailMode)mode;
      ImGui::ColorEdit4("Trail start", &t.settings.startColor.x);
      ImGui::ColorEdit4("Trail end", &t.settings.endColor.x);
      ImGui::DragFloat("Width", &t.settings.width, .01f, .01f, 10);
      ImGui::DragFloat("Lifetime", &t.settings.lifetime, .1f, 0, 120);
      ImGui::DragFloat("Maximum length", &t.settings.maximumLength, .1f, 0,
                       1000);
      ImGui::DragFloat("Retract speed", &t.settings.retractSpeed, .1f, 0, 100);
      ImGui::Checkbox("Trail collision", &t.settings.collisionEnabled);
      ImGui::Checkbox("Interactive", &t.settings.interactable);
      if (ImGui::Button("Retract now"))
        t.retracting = true;
    }
  }
  std::vector<std::string> behaviourTargets2D;
  behaviourTargets2D.reserve(s.sprites.size());
  for (const auto &candidate : s.sprites)
    if (candidate.name != a.name)
      behaviourTargets2D.push_back(candidate.name);
  DrawBehaviourComponents(a.behaviours, true, behaviourTargets2D);
  if (ImGui::Button("Remove object")) {
    for (GLuint texture : a.gifFrames)
      if (texture)
        glDeleteTextures(1, &texture);
    s.sprites.erase(s.sprites.begin() + s.selected2D);
    s.selected2D = -1;
  }
}
bool IsGrounded(const Studio &s, const std::string &name) {
  const Sprite *a = nullptr;
  for (const auto &x : s.sprites)
    if (x.name == name) {
      a = &x;
      break;
    }
  if (!a)
    return false;
  const float bottom = a->position.y + a->size.y * .5f;
  const float terrainY = TerrainYAt2D(a->position.x);
  if (std::isfinite(terrainY) && std::abs(bottom - terrainY) <= 4.0f)
    return true;
  for (const auto &b : s.sprites) {
    if (&b == a || !b.fixed || !b.visible)
      continue;
    const float left = b.position.x - b.size.x * .5f,
                right = b.position.x + b.size.x * .5f,
                top = b.position.y - b.size.y * .5f;
    if (a->position.x + a->size.x * .5f > left &&
        a->position.x - a->size.x * .5f < right &&
        std::abs(bottom - top) <= 3.0f)
      return true;
  }
  return false;
}
bool IsTouching(const Studio &s, const std::string &first,
                const std::string &second) {
  const Sprite *a = nullptr, *b = nullptr;
  for (const auto &x : s.sprites) {
    if (x.name == first)
      a = &x;
    if (x.name == second)
      b = &x;
  }
  if (!a || !b || a == b || !a->visible || !b->visible)
    return false;
  return std::abs(a->position.x - b->position.x) <
             (a->size.x + b->size.x) * .5f &&
         std::abs(a->position.y - b->position.y) <
             (a->size.y + b->size.y) * .5f;
}
void Shutdown(Studio &) {}
} // namespace Engine2D

// ===== ORIGINAL FILE: 3d.cpp =====

namespace Engine3D {
namespace Foundation3DDetail {
struct Vertex {
  glm::vec3 pos;
  glm::vec3 normal;
};
struct Mesh {
  GLuint vao = 0, vbo = 0, ebo = 0;
  GLsizei count = 0;
};
struct Model {
  std::string path;
  std::vector<Mesh> meshes;
};
std::vector<Model> models;
Mesh cube, sphereMesh, cylinderMesh, coneMesh, planeMesh, terrainMesh;
GLuint program = 0, fbo = 0, colorTex = 0, depthBuffer = 0;
GLuint skyboxProgram = 0, skyboxVao = 0;
Mesh Upload(const std::vector<Vertex> &vertices,
            const std::vector<unsigned> &indices);
static float TerrainHeight(float x, float z) {
  const float broad = std::sin(x * 0.19f) * 1.25f + std::cos(z * 0.16f) * 0.95f;
  const float detail = std::sin(x * 0.63f + z * 0.31f) * 0.22f +
                       std::cos(z * 0.71f - x * 0.27f) * 0.16f;
  return broad + detail;
}
Mesh TerrainMesh(int resolution = 128, float extent = 96.0f) {
  std::vector<Vertex> v;
  std::vector<unsigned> ix;
  v.reserve((size_t)(resolution + 1) * (resolution + 1));
  ix.reserve((size_t)resolution * resolution * 6);
  for (int z = 0; z <= resolution; ++z)
    for (int x = 0; x <= resolution; ++x) {
      const float u = (float)x / (float)resolution,
                  w = (float)z / (float)resolution;
      const float wx = (u - .5f) * extent, wz = (w - .5f) * extent;
      const float h = TerrainHeight(wx, wz), e = .035f;
      const float dx =
          (TerrainHeight(wx + e, wz) - TerrainHeight(wx - e, wz)) / (2 * e);
      const float dz =
          (TerrainHeight(wx, wz + e) - TerrainHeight(wx, wz - e)) / (2 * e);
      v.push_back({{wx, h, wz}, glm::normalize(glm::vec3(-dx, 1.0f, -dz))});
    }
  for (int z = 0; z < resolution; ++z)
    for (int x = 0; x < resolution; ++x) {
      unsigned a = (unsigned)(z * (resolution + 1) + x),
               b = a + (unsigned)resolution + 1;
      ix.insert(ix.end(), {a, b, a + 1, a + 1, b, b + 1});
    }
  return Upload(v, ix);
}
int width = 0, height = 0;
float yaw = 40.0f, pitch = 22.0f, distance = 11.0f;
glm::vec3 target{0, 0, 0};
glm::vec3 smoothedTarget{0, 0, 0};
float dashTimer = 0.0f, dashCooldownTimer = 0.0f;
static bool Key3D(const std::string &n) {
  SDL_Scancode c = SDL_GetScancodeFromName(n.c_str());
  const bool *k = SDL_GetKeyboardState(nullptr);
  return c != SDL_SCANCODE_UNKNOWN && k && k[c];
}
static UIStyle &DefaultUIStyle(Studio &s) {
  if (s.uiStyles.empty())
    s.uiStyles.push_back(UIStyle{});
  return s.uiStyles.front();
}
static void DrawUIEditor(Studio &s) {
  ImGui::Begin("UI Designer");
  if (ImGui::Button("Add panel")) {
    UIComponent c;
    c.name = "Panel " + std::to_string(s.uiComponents.size() + 1);
    s.uiComponents.push_back(c);
  }
  ImGui::SameLine();
  if (ImGui::Button("Add label")) {
    UIComponent c;
    c.type = "Label";
    c.name = "Label " + std::to_string(s.uiComponents.size() + 1);
    c.text = "Label";
    s.uiComponents.push_back(c);
  }
  ImGui::SameLine();
  if (ImGui::Button("Add image")) {
    ImGui::OpenPopup("ChooseUIImageAsset");
  }
  ImGui::SameLine();
  if (ImGui::Button("Add style")) {
    UIStyle st;
    st.name = "Style " + std::to_string(s.uiStyles.size() + 1);
    s.uiStyles.push_back(st);
  }

  if (ImGui::BeginPopup("ChooseUIImageAsset")) {
    ImGui::TextUnformatted("Choose an image from the Assets folder");
    ImGui::Separator();
    std::error_code imageEc;
    bool foundImage = false;
    if (fs::exists(s.assetFolder, imageEc) &&
        fs::is_directory(s.assetFolder, imageEc)) {
      for (const auto &entry : fs::directory_iterator(s.assetFolder, imageEc)) {
        if (imageEc)
          break;
        if (!entry.is_regular_file(imageEc))
          continue;
        const std::string ext = [&]() {
          std::string value = entry.path().extension().string();
          std::transform(
              value.begin(), value.end(), value.begin(),
              [](unsigned char ch) { return (char)std::tolower(ch); });
          return value;
        }();
        const bool supportedImage =
            ext == ".png" || ext == ".jpg" || ext == ".jpeg" || ext == ".bmp" ||
            ext == ".tga" || ext == ".psd" || ext == ".gif";
        if (!supportedImage)
          continue;
        foundImage = true;
        const std::string imagePath = entry.path().string();
        if (ImGui::MenuItem(entry.path().filename().string().c_str())) {
          UIComponent image;
          image.type = "Image";
          image.name = "Image " + std::to_string(s.uiComponents.size() + 1);
          image.text.clear();
          image.imagePath = imagePath;
          image.size = {180, 120};
          s.uiComponents.push_back(std::move(image));
          s.Log("Added UI image: " + imagePath);
          ImGui::CloseCurrentPopup();
          break;
        }
      }
    }
    if (!foundImage)
      ImGui::TextDisabled("No supported images found. Import PNG/JPG/BMP/etc. "
                          "in the Assets panel first.");
    ImGui::EndPopup();
  }
  ImGui::Separator();
  if (s.uiStyles.empty())
    s.uiStyles.push_back(UIStyle{});
  static int styleIndex = 0;
  styleIndex = std::clamp(styleIndex, 0, (int)s.uiStyles.size() - 1);
  if (ImGui::BeginCombo("Active style", s.uiStyles[styleIndex].name.c_str())) {
    for (int i = 0; i < (int)s.uiStyles.size(); ++i)
      if (ImGui::Selectable(s.uiStyles[i].name.c_str(), styleIndex == i))
        styleIndex = i;
    ImGui::EndCombo();
  }
  UIStyle &st = s.uiStyles[styleIndex];
  char sn[96];
  std::snprintf(sn, sizeof(sn), "%s", st.name.c_str());
  if (ImGui::InputText("Style name", sn, sizeof(sn)))
    st.name = sn;
  int shape = (int)st.shape;
  const char *shapes[] = {"Rectangle", "Rounded rectangle", "Circle",
                          "Triangle", "Custom"};
  if (ImGui::Combo("Shape", &shape, shapes, 5))
    st.shape = (UIShape)shape;
  ImGui::ColorEdit4("Background", &st.background.x);
  ImGui::Checkbox("Gradient background", &st.useGradient);
  ImGui::Checkbox("Three vertex colours", &st.useVertexColors);
  for (int i = 0; i < 3; i++) {
    std::string label = "Vertex colour " + std::to_string(i + 1);
    ImGui::ColorEdit4(label.c_str(), &st.vertexColors[i].x);
  }
  ImGui::Checkbox("Outline", &st.outlineEnabled);
  ImGui::ColorEdit4("Outline colour", &st.outlineColor.x);
  ImGui::DragFloat("Outline thickness", &st.outlineThickness, .1f, 0, 16);
  ImGui::DragFloat("Corner radius", &st.cornerRadius, .5f, 0, 64);
  ImGui::SliderFloat("Transparency", &st.transparency, 0, 1);
  ImGui::Separator();
  ImGui::TextUnformatted("Text style");
  char fn[96];
  std::snprintf(fn, sizeof(fn), "%s", st.text.font.c_str());
  if (ImGui::InputText("Font family label", fn, sizeof(fn)))
    st.text.font = fn;
  ImGui::DragFloat("Font size", &st.text.fontSize, .5f, 6, 120);
  ImGui::ColorEdit4("Text colour", &st.text.color.x);
  ImGui::ColorEdit4("Secondary text colour", &st.text.secondaryColor.x);
  ImGui::Checkbox("Bold", &st.text.bold);
  ImGui::Checkbox("Italic", &st.text.italic);
  ImGui::Checkbox("Underline", &st.text.underline);
  ImGui::Checkbox("Text gradient", &st.text.gradient);
  ImGui::DragFloat("Letter spacing", &st.text.letterSpacing, .1f, 0, 20);
  const char *aligns[] = {"Left", "Centre", "Right"};
  ImGui::Combo("Alignment", &st.text.alignment, aligns, 3);
  ImGui::Separator();
  ImGui::TextUnformatted("Components");
  for (int i = 0; i < (int)s.uiComponents.size(); ++i) {
    auto &c = s.uiComponents[i];
    ImGui::PushID(i);
    if (ImGui::TreeNode(c.name.c_str())) {
      char n[96], tx[256];
      std::snprintf(n, sizeof(n), "%s", c.name.c_str());
      std::snprintf(tx, sizeof(tx), "%s", c.text.c_str());
      if (ImGui::InputText("Name", n, sizeof(n)))
        c.name = n;
      if (c.type != "Image") {
        if (ImGui::InputText("Text", tx, sizeof(tx)))
          c.text = tx;
      } else {
        ImGui::TextWrapped("Image: %s", c.imagePath.c_str());
        if (ImGui::Button("Reload image"))
          Assets::LoadTexture(s, c.imagePath);
      }
      ImGui::DragFloat2("Position", &c.position.x, 1);
      ImGui::DragFloat2("Size", &c.size.x, 1, 1, 2000);
      ImGui::Checkbox("Visible", &c.visible);
      ImGui::Checkbox("Enabled", &c.enabled);
      if (ImGui::Button("Use active style"))
        c.styleName = st.name;
      if (ImGui::Button("Delete component")) {
        s.uiComponents.erase(s.uiComponents.begin() + i);
        ImGui::TreePop();
        ImGui::PopID();
        break;
      }
      ImGui::TreePop();
    }
    ImGui::PopID();
  }
  ImGui::End();
  ImGui::Begin("UI Preview");
  ImVec2 origin = ImGui::GetCursorScreenPos();
  ImVec2 avail = ImGui::GetContentRegionAvail();
  avail.x = std::max(avail.x, 100.0f);
  avail.y = std::max(avail.y, 100.0f);
  ImGui::InvisibleButton("##ui_preview_canvas", avail);
  ImDrawList *dl = ImGui::GetWindowDrawList();
  dl->AddRectFilled(origin, {origin.x + avail.x, origin.y + avail.y},
                    IM_COL32(25, 28, 35, 255));
  for (const auto &c : s.uiComponents) {
    if (!c.visible)
      continue;
    const UIStyle *style = &st;
    for (const auto &candidate : s.uiStyles)
      if (candidate.name == c.styleName) {
        style = &candidate;
        break;
      }
    ImVec2 a{origin.x + c.position.x, origin.y + c.position.y},
        b{a.x + c.size.x, a.y + c.size.y};
    ImU32 bg = ImGui::ColorConvertFloat4ToU32(
        ImVec4(style->background.x, style->background.y, style->background.z,
               style->background.w * style->transparency));
    if (c.type == "Image" && !c.imagePath.empty()) {
      const GLuint texture = Assets::LoadTexture(s, c.imagePath);
      if (texture) {
        dl->AddImage((ImTextureID)(intptr_t)texture, a, b, ImVec2(0, 0),
                     ImVec2(1, 1));
      } else {
        dl->AddRectFilled(a, b, IM_COL32(55, 35, 35, 255));
        dl->AddText(ImVec2(a.x + 8, a.y + 8), IM_COL32(255, 190, 190, 255),
                    "Image failed to load");
      }
      if (style->outlineEnabled)
        dl->AddRect(a, b, ImGui::ColorConvertFloat4ToU32(style->outlineColor),
                    style->cornerRadius, 0, style->outlineThickness);
      continue;
    }
    if (style->useGradient)
      dl->AddRectFilledMultiColor(
          a, b, ImGui::ColorConvertFloat4ToU32(style->vertexColors[0]),
          ImGui::ColorConvertFloat4ToU32(style->vertexColors[1]),
          ImGui::ColorConvertFloat4ToU32(style->vertexColors[2]), bg);
    else if (style->shape == UIShape::Circle)
      dl->AddCircleFilled({(a.x + b.x) * .5f, (a.y + b.y) * .5f},
                          std::min(c.size.x, c.size.y) * .5f, bg);
    else if (style->shape == UIShape::Triangle) {
      ImVec2 p1{(a.x + b.x) * .5f, a.y}, p2{b.x, b.y}, p3{a.x, b.y};
      dl->AddTriangleFilled(
          p1, p2, p3,
          style->useVertexColors
              ? ImGui::ColorConvertFloat4ToU32(style->vertexColors[0])
              : bg);
    } else if (style->shape == UIShape::RoundedRectangle)
      dl->AddRectFilled(a, b, bg, style->cornerRadius);
    else
      dl->AddRectFilled(a, b, bg);
    if (style->outlineEnabled)
      dl->AddRect(a, b, ImGui::ColorConvertFloat4ToU32(style->outlineColor),
                  style->cornerRadius, 0, style->outlineThickness);
    if (!c.text.empty()) {
      ImVec2 ts = ImGui::CalcTextSize(c.text.c_str());
      ImVec2 tp{a.x + 8, a.y + std::max(4.0f, (c.size.y - ts.y) * .5f)};
      if (style->text.alignment == 1)
        tp.x = a.x + (c.size.x - ts.x) * .5f;
      else if (style->text.alignment == 2)
        tp.x = b.x - ts.x - 8;
      dl->AddText(nullptr, style->text.fontSize, tp,
                  ImGui::ColorConvertFloat4ToU32(style->text.color),
                  c.text.c_str());
      if (style->text.underline)
        dl->AddLine({tp.x, tp.y + ts.y + 1}, {tp.x + ts.x, tp.y + ts.y + 1},
                    ImGui::ColorConvertFloat4ToU32(style->text.color));
    }
  }
  ImGui::End();
}

GLuint Compile(GLenum type, const char *code) {
  GLuint sh = glCreateShader(type);
  glShaderSource(sh, 1, &code, nullptr);
  glCompileShader(sh);
  GLint ok = 0;
  glGetShaderiv(sh, GL_COMPILE_STATUS, &ok);
  if (!ok) {
    char log[2048]{};
    glGetShaderInfoLog(sh, sizeof(log), nullptr, log);
    std::cerr << "Shader error: " << log << '\n';
    glDeleteShader(sh);
    return 0;
  }
  return sh;
}
GLuint Shader() {
  const char *vs = R"(#version 330 core
layout(location=0) in vec3 aPos;
layout(location=1) in vec3 aNormal;
layout(location=2) in vec3 aColor;
uniform mat4 uModel, uView, uProjection;
out vec3 nrm; out vec3 worldPos; out vec3 vertexColor;
void main(){vec4 p=uModel*vec4(aPos,1);worldPos=p.xyz;nrm=mat3(transpose(inverse(uModel)))*aNormal;vertexColor=aColor;gl_Position=uProjection*uView*p;})";
  const char *fs = R"(#version 330 core
in vec3 nrm; in vec3 worldPos; in vec3 vertexColor; out vec4 FragColor;
uniform float uUseVertexColor;
uniform vec3 uColor,uCameraPosition,uSunDirection,uSunColor,uPointPosition,uPointColor;
uniform vec3 uSpotPosition,uSpotDirection,uSpotColor;
uniform float uMetallic,uRoughness,uAO,uSunStrength,uPointStrength,uPointRange,uSpotStrength,uSpotRange,uSpotInnerCos,uSpotOuterCos,uAmbient;
const float PI=3.14159265359;
float DistributionGGX(vec3 N,vec3 H,float r){float a=r*r,a2=a*a;float nh=max(dot(N,H),0.0);float d=nh*nh*(a2-1.0)+1.0;return a2/max(PI*d*d,0.0001);}
float GeometrySchlick(float nv,float r){float k=(r+1.0);k=k*k/8.0;return nv/max(nv*(1.0-k)+k,0.0001);}
vec3 Fresnel(float hv,vec3 f0){return f0+(1.0-f0)*pow(1.0-hv,5.0);}
vec3 CookTorrance(vec3 N,vec3 V,vec3 L,vec3 radiance,vec3 albedo,float metallic,float roughness){vec3 H=normalize(V+L);float nv=max(dot(N,V),0.0),nl=max(dot(N,L),0.0);if(nl<=0.0)return vec3(0);vec3 f0=mix(vec3(0.04),albedo,metallic);vec3 F=Fresnel(max(dot(H,V),0.0),f0);float D=DistributionGGX(N,H,roughness);float G=GeometrySchlick(nv,roughness)*GeometrySchlick(nl,roughness);vec3 spec=(D*G*F)/max(4.0*nv*nl,0.001);vec3 kd=(vec3(1)-F)*(1.0-metallic);return (kd*albedo/PI+spec)*radiance*nl;}
void main(){vec3 N=normalize(nrm),V=normalize(uCameraPosition-worldPos);vec3 baseColor=uColor*mix(vec3(1.0),vertexColor,clamp(uUseVertexColor,0.0,1.0));float m=clamp(uMetallic,0.0,1.0),r=clamp(uRoughness,0.045,1.0);vec3 sunL=normalize(uSunDirection);vec3 sun=CookTorrance(N,V,sunL,uSunColor*uSunStrength,baseColor,m,r);vec3 delta=uPointPosition-worldPos;float d=sqrt(max(dot(delta,delta),0.05));float pointFade=clamp(1.0-d/max(uPointRange,0.001),0.0,1.0);vec3 pointL=length(delta)>0.0001?normalize(delta):vec3(0,1,0);vec3 point=CookTorrance(N,V,pointL,uPointColor*(uPointStrength*pointFade*pointFade/(d*d+1.0)),baseColor,m,r);vec3 spotDelta=uSpotPosition-worldPos;float spotDistance=length(spotDelta);vec3 spotL=spotDistance>0.0001?spotDelta/spotDistance:vec3(0,1,0);vec3 toSpot=spotDistance>0.0001?-spotDelta/spotDistance:normalize(uSpotDirection);float coneCos=dot(toSpot,normalize(uSpotDirection));float cone=clamp((coneCos-uSpotOuterCos)/max(uSpotInnerCos-uSpotOuterCos,0.0001),0.0,1.0);float spotFade=clamp(1.0-spotDistance/max(uSpotRange,0.001),0.0,1.0);vec3 spot=CookTorrance(N,V,spotL,uSpotColor*(uSpotStrength*cone*spotFade*spotFade/(spotDistance*spotDistance+1.0)),baseColor,m,r);vec3 ambient=baseColor*uAmbient*clamp(uAO,0.0,1.0);vec3 color=ambient+sun+point+spot;color=color/(color+vec3(1.0));color=pow(color,vec3(1.0/2.2));FragColor=vec4(color,1.0);})";
  GLuint v = Compile(GL_VERTEX_SHADER, vs), f = Compile(GL_FRAGMENT_SHADER, fs);
  if (!v || !f) {
    if (v)
      glDeleteShader(v);
    if (f)
      glDeleteShader(f);
    return 0;
  }
  GLuint p = glCreateProgram();
  glAttachShader(p, v);
  glAttachShader(p, f);
  glLinkProgram(p);
  glDeleteShader(v);
  glDeleteShader(f);
  GLint ok = 0;
  glGetProgramiv(p, GL_LINK_STATUS, &ok);
  if (!ok) {
    char log[2048]{};
    glGetProgramInfoLog(p, sizeof(log), nullptr, log);
    std::cerr << "Link error: " << log << '\n';
    glDeleteProgram(p);
    return 0;
  }
  return p;
}
GLuint BuildSkyboxProgram() {
  const char *vs = R"GLSL(#version 330 core
out vec2 vUV;
void main(){vec2 p=vec2((gl_VertexID<<1)&2,gl_VertexID&2);vUV=p;gl_Position=vec4(p*2.0-1.0,1.0,1.0);})GLSL";
  const char *fs = R"GLSL(#version 330 core
in vec2 vUV; out vec4 FragColor;
uniform mat4 uInvView; uniform mat4 uInvProjection;
void main(){
 vec2 ndc=vUV*2.0-1.0; vec4 rayView=uInvProjection*vec4(ndc,1.0,1.0);
 vec3 ray=normalize(mat3(uInvView)*normalize(rayView.xyz/rayView.w));
 float h=clamp(ray.y*0.5+0.5,0.0,1.0);
 vec3 sky=mix(vec3(0.42,0.58,0.72),vec3(0.035,0.10,0.23),smoothstep(0.0,0.92,h));
 vec3 sunDir=normalize(vec3(-0.45,0.55,-0.70)); float sun=max(dot(ray,sunDir),0.0);
 // A smaller, sharper sun with a restrained atmospheric halo.
 sky+=vec3(1.0,0.78,0.48)*pow(sun,420.0)*1.8;
 sky+=vec3(1.0,0.62,0.34)*pow(sun,28.0)*0.08;
 // Volumetric-looking procedural cloud banks. Domain-warped value noise
 // creates broad, connected cloud shapes instead of the old sine-wave bands.
 vec2 cp=ray.xz/max(ray.y+0.22,0.12);
 cp=cp*1.65+vec2(0.018,-0.012);
 vec2 cell=floor(cp*2.0), f=fract(cp*2.0); f=f*f*(3.0-2.0*f);
 float n00=fract(sin(dot(cell,vec2(127.1,311.7)))*43758.5453);
 float n10=fract(sin(dot(cell+vec2(1,0),vec2(127.1,311.7)))*43758.5453);
 float n01=fract(sin(dot(cell+vec2(0,1),vec2(127.1,311.7)))*43758.5453);
 float n11=fract(sin(dot(cell+vec2(1,1),vec2(127.1,311.7)))*43758.5453);
 float cloudNoise=mix(mix(n00,n10,f.x),mix(n01,n11,f.x),f.y);
 float detail=sin(cp.x*5.7+sin(cp.y*3.1))*0.08+sin(cp.y*7.3)*0.05;
 float cloudMask=smoothstep(0.56,0.76,cloudNoise+detail);
 cloudMask*=smoothstep(0.035,0.22,ray.y);
 vec3 cloudColor=mix(vec3(0.48,0.58,0.69),vec3(0.94,0.96,1.0),clamp(ray.y*1.4,0.0,1.0));
 sky=mix(sky,cloudColor,cloudMask*0.78);
 if(ray.y<0.0) sky=mix(vec3(0.16,0.19,0.15),sky,smoothstep(-0.08,0.04,ray.y));
 FragColor=vec4(sky,1.0);
})GLSL";
  GLuint v = Compile(GL_VERTEX_SHADER, vs), f = Compile(GL_FRAGMENT_SHADER, fs);
  if (!v || !f) {
    if (v)
      glDeleteShader(v);
    if (f)
      glDeleteShader(f);
    return 0;
  }
  GLuint p = glCreateProgram();
  glAttachShader(p, v);
  glAttachShader(p, f);
  glLinkProgram(p);
  glDeleteShader(v);
  glDeleteShader(f);
  GLint ok = 0;
  glGetProgramiv(p, GL_LINK_STATUS, &ok);
  if (!ok) {
    char log[2048]{};
    glGetProgramInfoLog(p, sizeof(log), nullptr, log);
    std::cerr << "Skybox link error: " << log << '\n';
    glDeleteProgram(p);
    return 0;
  }
  return p;
}

Mesh Upload(const std::vector<Vertex> &vertices,
            const std::vector<unsigned> &indices) {
  Mesh m;
  m.count = (GLsizei)indices.size();
  if (vertices.empty() || indices.empty())
    return m;
  glGenVertexArrays(1, &m.vao);
  glGenBuffers(1, &m.vbo);
  glGenBuffers(1, &m.ebo);
  glBindVertexArray(m.vao);
  glBindBuffer(GL_ARRAY_BUFFER, m.vbo);
  glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex),
               vertices.data(), GL_STATIC_DRAW);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m.ebo);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned),
               indices.data(), GL_STATIC_DRAW);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                        (void *)offsetof(Vertex, pos));
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                        (void *)offsetof(Vertex, normal));
  glEnableVertexAttribArray(1);
  glBindVertexArray(0);
  return m;
}
void DestroyMesh(Mesh &m) {
  if (m.ebo)
    glDeleteBuffers(1, &m.ebo);
  if (m.vbo)
    glDeleteBuffers(1, &m.vbo);
  if (m.vao)
    glDeleteVertexArrays(1, &m.vao);
  m = {};
}
Mesh Cube() {
  const glm::vec3 corners[8] = {{-.5f, -.5f, -.5f}, {.5f, -.5f, -.5f},
                                {.5f, .5f, -.5f},   {-.5f, .5f, -.5f},
                                {-.5f, -.5f, .5f},  {.5f, -.5f, .5f},
                                {.5f, .5f, .5f},    {-.5f, .5f, .5f}};
  const int faces[6][4] = {{4, 5, 6, 7}, {1, 0, 3, 2}, {0, 4, 7, 3},
                           {5, 1, 2, 6}, {3, 7, 6, 2}, {0, 1, 5, 4}};
  const glm::vec3 normals[6] = {{0, 0, 1}, {0, 0, -1}, {-1, 0, 0},
                                {1, 0, 0}, {0, 1, 0},  {0, -1, 0}};
  std::vector<Vertex> v;
  std::vector<unsigned> ix;
  for (int f = 0; f < 6; f++) {
    unsigned base = (unsigned)v.size();
    for (int k = 0; k < 4; k++)
      v.push_back({corners[faces[f][k]], normals[f]});
    for (unsigned i : {0u, 1u, 2u, 0u, 2u, 3u})
      ix.push_back(base + i);
  }
  return Upload(v, ix);
}
Mesh Sphere() {
  constexpr int rings = 20, segments = 32;
  std::vector<Vertex> v;
  std::vector<unsigned> ix;
  v.reserve((rings + 1) * (segments + 1));
  ix.reserve(rings * segments * 6);
  for (int y = 0; y <= rings; ++y) {
    const float t = (float)y / (float)rings, theta = t * glm::pi<float>();
    for (int x = 0; x <= segments; ++x) {
      const float u = (float)x / (float)segments,
                  phi = u * glm::two_pi<float>();
      glm::vec3 n(std::sin(theta) * std::cos(phi), std::cos(theta),
                  std::sin(theta) * std::sin(phi));
      v.push_back({n * .5f, n});
    }
  }
  for (int y = 0; y < rings; ++y)
    for (int x = 0; x < segments; ++x) {
      unsigned a = (unsigned)(y * (segments + 1) + x),
               b = a + (unsigned)segments + 1;
      ix.insert(ix.end(), {a, b, a + 1, a + 1, b, b + 1});
    }
  return Upload(v, ix);
}
Mesh Cylinder() {
  constexpr int segments = 32;
  std::vector<Vertex> v;
  std::vector<unsigned> ix;
  for (int i = 0; i <= segments; ++i) {
    float a = glm::two_pi<float>() * (float)i / segments;
    glm::vec3 n(std::cos(a), 0, std::sin(a));
    v.push_back({{n.x * .5f, -.5f, n.z * .5f}, n});
    v.push_back({{n.x * .5f, .5f, n.z * .5f}, n});
  }
  for (unsigned i = 0; i < segments; ++i) {
    unsigned a = i * 2, b = a + 2;
    ix.insert(ix.end(), {a, a + 1, b, a + 1, b + 1, b});
  }
  for (int cap = 0; cap < 2; ++cap) {
    glm::vec3 normal = cap ? glm::vec3(0, 1, 0) : glm::vec3(0, -1, 0);
    unsigned center = (unsigned)v.size();
    v.push_back({{0, cap ? .5f : -.5f, 0}, normal});
    unsigned rim = (unsigned)v.size();
    for (int i = 0; i < segments; ++i) {
      float a = glm::two_pi<float>() * (float)i / segments;
      v.push_back(
          {{.5f * std::cos(a), cap ? .5f : -.5f, .5f * std::sin(a)}, normal});
    }
    for (unsigned i = 0; i < segments; ++i) {
      unsigned a = rim + i, b = rim + (i + 1) % segments;
      if (cap)
        ix.insert(ix.end(), {center, a, b});
      else
        ix.insert(ix.end(), {center, b, a});
    }
  }
  return Upload(v, ix);
}
Mesh Cone() {
  constexpr int segments = 32;
  std::vector<Vertex> v;
  std::vector<unsigned> ix;
  for (int i = 0; i < segments; ++i) {
    float a = glm::two_pi<float>() * (float)i / segments,
          b = glm::two_pi<float>() * (float)(i + 1) / segments;
    glm::vec3 p0(.5f * std::cos(a), -.5f, .5f * std::sin(a)),
        p1(.5f * std::cos(b), -.5f, .5f * std::sin(b)), tip(0, .5f, 0);
    glm::vec3 n0 = glm::normalize(glm::vec3(std::cos(a), .5f, std::sin(a))),
              n1 = glm::normalize(glm::vec3(std::cos(b), .5f, std::sin(b)));
    unsigned base = (unsigned)v.size();
    v.push_back({p0, n0});
    v.push_back({p1, n1});
    v.push_back({tip, glm::normalize(n0 + n1)});
    ix.insert(ix.end(), {base, base + 1, base + 2});
  }
  glm::vec3 down(0, -1, 0);
  unsigned center = (unsigned)v.size();
  v.push_back({{0, -.5f, 0}, down});
  unsigned rim = (unsigned)v.size();
  for (int i = 0; i < segments; ++i) {
    float a = glm::two_pi<float>() * (float)i / segments;
    v.push_back({{.5f * std::cos(a), -.5f, .5f * std::sin(a)}, down});
  }
  for (unsigned i = 0; i < segments; ++i)
    ix.insert(ix.end(), {center, rim + (i + 1) % segments, rim + i});
  return Upload(v, ix);
}
Mesh Plane() {
  std::vector<Vertex> v = {{{-.5f, 0, -.5f}, {0, 1, 0}},
                           {{-.5f, 0, .5f}, {0, 1, 0}},
                           {{.5f, 0, .5f}, {0, 1, 0}},
                           {{.5f, 0, -.5f}, {0, 1, 0}}};
  return Upload(v, {0, 1, 2, 0, 2, 3});
}
Mesh &PrimitiveMesh(int type) {
  switch (type) {
  case 1:
    return sphereMesh;
  case 2:
    return cylinderMesh;
  case 3:
    return coneMesh;
  case 4:
    return planeMesh;
  case 5:
    return terrainMesh;
  default:
    return cube;
  }
}
void AddPrimitive(Studio &s, int type, const char *baseName) {
  Object3D o;
  o.name = MakeUniqueStudioObjectName(s, baseName && *baseName ? baseName
                                                               : "Object");
  o.primitiveType = type;
  if (type == 4) {
    o.scale = {4.0f, 1.0f, 4.0f};
  }
  if (type == 5) {
    o.scale = {1.0f, 1.0f, 1.0f};
    o.color = {0.24f, 0.43f, 0.19f};
    o.physics.enabled = true;
    o.physics.isKinematic = true;
    o.physics.useGravity = false;
    o.physics.friction = .9f;
    o.roughness = .92f;
  }
  s.objects.push_back(o);
  s.selected3D = (int)s.objects.size() - 1;
}
void AddCameraObject(Studio &s) {
  Object3D camera;
  camera.name = MakeUniqueStudioObjectName(s, "Camera");
  camera.isCamera = true;
  camera.primitiveType = (int)PrimitiveType::Cube;
  camera.position = s.firstPersonCamera.position;
  camera.rotation = glm::vec3(-s.firstPersonCamera.pitch,
                              -s.firstPersonCamera.yaw - 90.0f, 0.0f);
  if (s.selected3D >= 0 && s.selected3D < (int)s.objects.size()) {
    const Object3D &targetObject = s.objects[s.selected3D];
    if (!targetObject.isCamera && !targetObject.isLight &&
        targetObject.primitiveType != (int)PrimitiveType::Terrain)
      camera.camera.targetObject = targetObject.name;
  }
  if (camera.camera.targetObject.empty()) {
    for (const Object3D &candidate : s.objects) {
      if (!candidate.isCamera && !candidate.isLight && candidate.visible &&
          candidate.primitiveType != (int)PrimitiveType::Terrain) {
        camera.camera.targetObject = candidate.name;
        break;
      }
    }
  }
  camera.physics.enabled = false;
  camera.colliderEnabled = false;
  camera.camera.pathStart = camera.position + glm::vec3(-4.0f, 2.0f, 4.0f);
  camera.camera.pathEnd = camera.position + glm::vec3(4.0f, 2.0f, -4.0f);
  s.objects.push_back(camera);
  s.selected3D = (int)s.objects.size() - 1;
  s.activeCamera3D = s.selected3D;
  s.Log("Camera object created. Choose a controller in its Inspector.");
}

glm::vec3 CameraForward(const FirstPersonCamera &c);

void AddLightObject(Studio &s, StudioLightType type) {
  Object3D light;
  light.name = MakeUniqueStudioObjectName(
      s, type == StudioLightType::Directional ? "Directional Light"
         : type == StudioLightType::Spot      ? "Spot Light"
                                              : "Point Light");
  light.isLight = true;
  light.colliderEnabled = false;
  light.physics.enabled = false;
  light.position =
      s.firstPersonCamera.position + CameraForward(s.firstPersonCamera) * 4.0f;
  light.light.type = type;
  light.light.direction = -CameraForward(s.firstPersonCamera);
  light.light.intensity = type == StudioLightType::Directional ? 2.0f : 24.0f;
  s.objects.push_back(light);
  s.selected3D = (int)s.objects.size() - 1;
  s.Log("Scene light created. Configure its type, colour, intensity and range "
        "in the Inspector.");
}
void Resize(int w, int h) {
  w = std::max(w, 1);
  h = std::max(h, 1);
  if (w == width && h == height)
    return;
  width = w;
  height = h;
  if (!fbo)
    glGenFramebuffers(1, &fbo);
  if (!colorTex)
    glGenTextures(1, &colorTex);
  if (!depthBuffer)
    glGenRenderbuffers(1, &depthBuffer);
  glBindTexture(GL_TEXTURE_2D, colorTex);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               nullptr);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glBindRenderbuffer(GL_RENDERBUFFER, depthBuffer);
  glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, w, h);
  GLint old = 0;
  glGetIntegerv(GL_FRAMEBUFFER_BINDING, &old);
  glBindFramebuffer(GL_FRAMEBUFFER, fbo);
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                         colorTex, 0);
  glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT,
                            GL_RENDERBUFFER, depthBuffer);
  if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    std::cerr << "Incomplete 3D framebuffer\n";
  glBindFramebuffer(GL_FRAMEBUFFER, (GLuint)old);
}
glm::vec3 CameraForward(const FirstPersonCamera &c) {
  const float y = glm::radians(c.yaw), p = glm::radians(c.pitch);
  return glm::normalize(glm::vec3(std::cos(y) * std::cos(p), std::sin(p),
                                  std::sin(y) * std::cos(p)));
}
struct GridNode {
  int x = 0, z = 0;
  bool operator==(const GridNode &o) const { return x == o.x && z == o.z; }
};
struct GridHash {
  size_t operator()(const GridNode &n) const {
    return (static_cast<size_t>(static_cast<unsigned>(n.x)) * 73856093u) ^
           (static_cast<size_t>(static_cast<unsigned>(n.z)) * 19349663u);
  }
};
float Heuristic(const GridNode &a, const GridNode &b) {
  const float dx = (float)std::abs(a.x - b.x), dz = (float)std::abs(a.z - b.z);
  return std::max(dx, dz) + (1.41421356f - 1.0f) * std::min(dx, dz);
}
bool Blocked(const Studio &s, const Object3D &mover, const GridNode &n,
             float cell, float y, float radius) {
  const float x = n.x * cell, z = n.z * cell;
  for (const auto &o : s.objects) {
    if (&o == &mover || !o.colliderEnabled)
      continue;
    const glm::vec3 half = glm::abs(o.scale) * 0.5f;
    if (y + 1.0f < o.position.y - half.y || y - 0.25f > o.position.y + half.y)
      continue;
    if (std::abs(x - o.position.x) < half.x + radius &&
        std::abs(z - o.position.z) < half.z + radius)
      return true;
  }
  return false;
}
std::vector<glm::vec3> FindPath(const Studio &s, const Object3D &mover,
                                const glm::vec3 &start, const glm::vec3 &goal,
                                float radius) {
  constexpr float cell = 1.0f;
  GridNode begin{(int)std::lround(start.x / cell),
                 (int)std::lround(start.z / cell)};
  GridNode end{(int)std::lround(goal.x / cell),
               (int)std::lround(goal.z / cell)};
  if (begin == end)
    return {goal};
  const int minX = std::min(begin.x, end.x) - 28,
            maxX = std::max(begin.x, end.x) + 28;
  const int minZ = std::min(begin.z, end.z) - 28,
            maxZ = std::max(begin.z, end.z) + 28;
  struct Entry {
    GridNode node;
    float f;
    bool operator<(const Entry &o) const { return f > o.f; }
  };
  std::priority_queue<Entry> open;
  std::unordered_map<GridNode, GridNode, GridHash> came;
  std::unordered_map<GridNode, float, GridHash> cost;
  std::unordered_set<GridNode, GridHash> closed;
  open.push({begin, Heuristic(begin, end)});
  cost[begin] = 0.0f;
  const GridNode dirs[8] = {{1, 0}, {-1, 0}, {0, 1},  {0, -1},
                            {1, 1}, {1, -1}, {-1, 1}, {-1, -1}};
  bool found = false;
  int expanded = 0;
  while (!open.empty() && expanded < 18000) {
    GridNode current = open.top().node;
    open.pop();
    if (current == end) {
      found = true;
      break;
    }
    if (!closed.insert(current).second)
      continue;
    ++expanded;
    for (const auto &d : dirs) {
      GridNode next{current.x + d.x, current.z + d.z};
      if (next.x < minX || next.x > maxX || next.z < minZ || next.z > maxZ)
        continue;
      if (!(next == end) && Blocked(s, mover, next, cell, start.y, radius))
        continue;
      if (d.x && d.z) {
        GridNode sideA{current.x + d.x, current.z},
            sideB{current.x, current.z + d.z};
        if (Blocked(s, mover, sideA, cell, start.y, radius) ||
            Blocked(s, mover, sideB, cell, start.y, radius))
          continue;
      }
      const float candidate =
          cost[current] + ((d.x && d.z) ? 1.41421356f : 1.0f);
      auto it = cost.find(next);
      if (it == cost.end() || candidate < it->second) {
        cost[next] = candidate;
        came[next] = current;
        open.push({next, candidate + Heuristic(next, end)});
      }
    }
  }
  if (!found)
    return {};
  std::vector<GridNode> nodes;
  GridNode cur = end;
  nodes.push_back(cur);
  while (!(cur == begin)) {
    auto it = came.find(cur);
    if (it == came.end())
      return {};
    cur = it->second;
    nodes.push_back(cur);
  }
  std::reverse(nodes.begin(), nodes.end());
  std::vector<glm::vec3> result;
  result.reserve(nodes.size());
  for (size_t i = 1; i < nodes.size(); ++i)
    result.push_back({nodes[i].x * cell, start.y, nodes[i].z * cell});
  if (!result.empty())
    result.back() = goal;
  return result;
}
bool SegmentHitsAABB(const glm::vec3 &from, const glm::vec3 &to,
                     const glm::vec3 &center, const glm::vec3 &half) {
  const glm::vec3 d = to - from, lo = center - half, hi = center + half;
  float t0 = 0.0f, t1 = 1.0f;
  for (int axis = 0; axis < 3; ++axis) {
    const float origin = from[axis], delta = d[axis];
    if (std::abs(delta) < 1e-7f) {
      if (origin < lo[axis] || origin > hi[axis])
        return false;
      continue;
    }
    float a = (lo[axis] - origin) / delta, b = (hi[axis] - origin) / delta;
    if (a > b)
      std::swap(a, b);
    t0 = std::max(t0, a);
    t1 = std::min(t1, b);
    if (t0 > t1)
      return false;
  }
  return true;
}
void UpdateNavigation(Studio &s, float dt) {
  for (auto &o : s.objects) {
    auto &nav = o.navigation;
    if (!nav.enabled || nav.waypoints.empty())
      continue;
    if (nav.waypointIndex >= nav.waypoints.size()) {
      if (nav.loop)
        nav.waypointIndex = 0;
      else {
        nav.enabled = false;
        continue;
      }
    }
    if (nav.recalculate || nav.path.empty()) {
      nav.path = FindPath(s, o, o.position, nav.waypoints[nav.waypointIndex],
                          nav.agentRadius);
      nav.pathIndex = 0;
      nav.recalculate = false;
      if (nav.path.empty()) {
        s.Log("A*: no path found for " + o.name);
        nav.enabled = false;
        continue;
      }
    }
    float remaining = std::max(0.0f, nav.speed) * dt;
    while (remaining > 0.0f && nav.pathIndex < nav.path.size()) {
      glm::vec3 delta = nav.path[nav.pathIndex] - o.position;
      float len = glm::length(delta);
      if (len <= std::max(nav.tolerance, 0.01f)) {
        o.position = nav.path[nav.pathIndex++];
        continue;
      }
      glm::vec3 dir = delta / len;
      float step = std::min(remaining, len);
      o.position += dir * step;
      remaining -= step;
      o.rotation.y = glm::degrees(std::atan2(-dir.x, -dir.z));
      if (step >= len - 0.0001f)
        ++nav.pathIndex;
      else
        break;
    }
    if (nav.pathIndex >= nav.path.size()) {
      o.position = nav.waypoints[nav.waypointIndex];
      ++nav.waypointIndex;
      nav.path.clear();
      nav.pathIndex = 0;
      nav.recalculate = true;
      if (nav.waypointIndex >= nav.waypoints.size() && !nav.loop)
        nav.enabled = false;
    }
  }
}
void UpdateProjectiles(Studio &s, float dt) {
  for (auto &p : s.projectiles) {
    if (!p.active)
      continue;
    p.age += dt;
    if (p.age >= p.lifetime) {
      p.active = false;
      continue;
    }
    glm::vec3 next = p.position + p.velocity * dt;
    for (auto &o : s.objects) {
      if (!o.visible || !o.colliderEnabled || o.name == p.owner)
        continue;
      const glm::vec3 half = glm::abs(o.scale) * 0.5f + glm::vec3(p.radius);
      if (SegmentHitsAABB(p.position, next, o.position, half)) {
        if (o.healthEnabled) {
          o.health = std::max(0.0f, o.health - p.damage);
          if (o.health <= 0.0f && o.physics.enabled)
            o.physics.velocity = glm::vec3(0.0f);
          s.Log("Pulse hit: " + o.name + " | health " +
                std::to_string((int)o.health));
        } else
          s.Log("Pulse collision: " + p.owner + " -> " + o.name);
        p.active = false;
        break;
      }
    }
    if (p.active)
      p.position = next;
  }
  s.projectiles.erase(
      std::remove_if(s.projectiles.begin(), s.projectiles.end(),
                     [](const Projectile3D &p) { return !p.active; }),
      s.projectiles.end());
}

void Render(const Studio &s) {
  if (!program || width <= 0 || height <= 0)
    return;
  GLint oldFbo = 0, oldVp[4];
  glGetIntegerv(GL_FRAMEBUFFER_BINDING, &oldFbo);
  glGetIntegerv(GL_VIEWPORT, oldVp);
  GLboolean oldDepth = glIsEnabled(GL_DEPTH_TEST),
            oldCull = glIsEnabled(GL_CULL_FACE),
            oldScissor = glIsEnabled(GL_SCISSOR_TEST);
  glBindFramebuffer(GL_FRAMEBUFFER, fbo);
  glViewport(0, 0, width, height);
  glDisable(GL_SCISSOR_TEST);
  glEnable(GL_DEPTH_TEST);
  glDisable(GL_CULL_FACE);
  glClearColor(.075f, .09f, .13f, 1);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glm::vec3 eye, renderTarget;
  float renderFov = 55.0f, renderNear = 0.1f, renderFar = 500.0f;
  const Object3D *activeCamera = nullptr;
  if (s.playing && s.activeCamera3D >= 0 &&
      s.activeCamera3D < static_cast<int>(s.objects.size())) {
    const Object3D &candidate = s.objects[s.activeCamera3D];
    if (candidate.isCamera && candidate.visible)
      activeCamera = &candidate;
  }
  if (activeCamera) {
    eye = activeCamera->position;
    const float yawRadians = glm::radians(activeCamera->rotation.y);
    const float pitchRadians = glm::radians(activeCamera->rotation.x);
    const glm::vec3 forward = glm::normalize(glm::vec3(
        -std::sin(yawRadians) * std::cos(pitchRadians), -std::sin(pitchRadians),
        -std::cos(yawRadians) * std::cos(pitchRadians)));
    renderTarget = eye + forward;
    renderFov = activeCamera->camera.fieldOfView;
    renderNear = activeCamera->camera.nearClip;
    renderFar = activeCamera->camera.farClip;
  } else if (s.firstPersonCamera.enabled) {
    eye = s.firstPersonCamera.position;
    renderTarget = eye + CameraForward(s.firstPersonCamera);
  } else {
    float a = glm::radians(yaw), b = glm::radians(pitch);
    renderTarget = target;
    eye = renderTarget + distance * glm::vec3(std::cos(b) * std::sin(a),
                                              std::sin(b),
                                              std::cos(b) * std::cos(a));
  }
  renderNear = std::max(0.001f, renderNear);
  if (gWorldSettings.enabled)
    renderFar = std::max(renderFar, WorldFarClip());
  renderFar = std::max(renderFar, renderNear + 1.0f);
  glm::mat4 view = glm::lookAt(eye, renderTarget, glm::vec3(0, 1, 0));
  glm::mat4 proj =
      glm::perspective(glm::radians(renderFov), (float)width / (float)height,
                       renderNear, renderFar);
  // Draw the sky first in the actual 3D editor framebuffer. The older
  // standalone sky shader was not part of this renderer, which is why the
  // 3D Scene panel could remain a flat clear colour.
  if (skyboxProgram && skyboxVao) {
    glDisable(GL_DEPTH_TEST);
    glDepthMask(GL_FALSE);
    glDisable(GL_CULL_FACE);
    glUseProgram(skyboxProgram);
    glBindVertexArray(skyboxVao);
    const glm::mat4 invView = glm::inverse(view),
                    invProjection = glm::inverse(proj);
    glUniformMatrix4fv(glGetUniformLocation(skyboxProgram, "uInvView"), 1,
                       GL_FALSE, glm::value_ptr(invView));
    glUniformMatrix4fv(glGetUniformLocation(skyboxProgram, "uInvProjection"), 1,
                       GL_FALSE, glm::value_ptr(invProjection));
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);
    glDepthMask(GL_TRUE);
    glEnable(GL_DEPTH_TEST);
  }
  glUseProgram(program);
  glUniformMatrix4fv(glGetUniformLocation(program, "uView"), 1, GL_FALSE,
                     glm::value_ptr(view));
  glUniformMatrix4fv(glGetUniformLocation(program, "uProjection"), 1, GL_FALSE,
                     glm::value_ptr(proj));
  glUniform3fv(glGetUniformLocation(program, "uCameraPosition"), 1,
               glm::value_ptr(eye));
  glUniform3fv(glGetUniformLocation(program, "uSunDirection"), 1,
               glm::value_ptr(s.lighting.sunDirection));
  glUniform3fv(glGetUniformLocation(program, "uSunColor"), 1,
               glm::value_ptr(s.lighting.sunColor));
  glUniform3fv(glGetUniformLocation(program, "uPointPosition"), 1,
               glm::value_ptr(s.lighting.pointPosition));
  glUniform3fv(glGetUniformLocation(program, "uPointColor"), 1,
               glm::value_ptr(s.lighting.pointColor));
  glUniform1f(glGetUniformLocation(program, "uSunStrength"),
              s.lighting.sunStrength);
  glUniform1f(glGetUniformLocation(program, "uPointStrength"),
              s.lighting.pointStrength);
  glUniform1f(glGetUniformLocation(program, "uPointRange"), 1000.0f);
  glUniform1f(glGetUniformLocation(program, "uAmbient"),
              s.lighting.ambientStrength);
  glm::vec3 spotPosition(0.0f), spotDirection(0.0f, -1.0f, 0.0f),
      spotColor(1.0f);
  float spotStrength = 0.0f, spotRange = 1.0f, spotInnerCos = 0.95f,
        spotOuterCos = 0.90f;
  for (const Object3D &lightObject : s.objects) {
    if (!lightObject.isLight || !lightObject.light.enabled)
      continue;
    const auto &l = lightObject.light;
    if (l.type == StudioLightType::Directional) {
      glm::vec3 direction = glm::length(l.direction) > 0.001f
                                ? -glm::normalize(l.direction)
                                : glm::vec3(0, 1, 0);
      glUniform3fv(glGetUniformLocation(program, "uSunDirection"), 1,
                   glm::value_ptr(direction));
      glUniform3fv(glGetUniformLocation(program, "uSunColor"), 1,
                   glm::value_ptr(l.color));
      glUniform1f(glGetUniformLocation(program, "uSunStrength"), l.intensity);
    } else if (l.type == StudioLightType::Point) {
      glUniform3fv(glGetUniformLocation(program, "uPointPosition"), 1,
                   glm::value_ptr(lightObject.position));
      glUniform3fv(glGetUniformLocation(program, "uPointColor"), 1,
                   glm::value_ptr(l.color));
      glUniform1f(glGetUniformLocation(program, "uPointStrength"), l.intensity);
      glUniform1f(glGetUniformLocation(program, "uPointRange"),
                  std::max(0.5f, l.range));
    } else if (l.type == StudioLightType::Spot && spotStrength <= 0.0f) {
      spotPosition = lightObject.position;
      spotDirection = glm::length(l.direction) > 0.001f
                          ? glm::normalize(l.direction)
                          : glm::vec3(0, -1, 0);
      spotColor = l.color;
      spotStrength = l.intensity;
      spotRange = std::max(0.5f, l.range);
      spotInnerCos = std::cos(glm::radians(l.innerAngle));
      spotOuterCos = std::cos(glm::radians(l.outerAngle));
    }
  }
  glUniform3fv(glGetUniformLocation(program, "uSpotPosition"), 1,
               glm::value_ptr(spotPosition));
  glUniform3fv(glGetUniformLocation(program, "uSpotDirection"), 1,
               glm::value_ptr(spotDirection));
  glUniform3fv(glGetUniformLocation(program, "uSpotColor"), 1,
               glm::value_ptr(spotColor));
  glUniform1f(glGetUniformLocation(program, "uSpotStrength"), spotStrength);
  glUniform1f(glGetUniformLocation(program, "uSpotRange"), spotRange);
  glUniform1f(glGetUniformLocation(program, "uSpotInnerCos"), spotInnerCos);
  glUniform1f(glGetUniformLocation(program, "uSpotOuterCos"), spotOuterCos);
  for (size_t i = 0; i < s.objects.size(); ++i) {
    const Object3D &obj = s.objects[i];
    if (!obj.visible || obj.isCamera || obj.isLight)
      continue;
    if (gWorldSettings.enabled &&
        obj.primitiveType == (int)PrimitiveType::Terrain)
      continue;
    glUniform1f(glGetUniformLocation(program, "uUseVertexColor"), 0.0f);
    glm::mat4 model(1.0f);
    model = glm::translate(model, obj.position);
    model = glm::rotate(model, glm::radians(obj.rotation.x), {1, 0, 0});
    model = glm::rotate(model, glm::radians(obj.rotation.y), {0, 1, 0});
    model = glm::rotate(model, glm::radians(obj.rotation.z), {0, 0, 1});
    model = glm::scale(model, obj.scale);
    glUniformMatrix4fv(glGetUniformLocation(program, "uModel"), 1, GL_FALSE,
                       glm::value_ptr(model));
    glm::vec3 c =
        i == (size_t)s.selected3D
            ? glm::min(obj.color + glm::vec3(.25f, .16f, 0), glm::vec3(1))
            : obj.color;
    glUniform3fv(glGetUniformLocation(program, "uColor"), 1, glm::value_ptr(c));
    glUniform1f(glGetUniformLocation(program, "uMetallic"), obj.metallic);
    glUniform1f(glGetUniformLocation(program, "uRoughness"), obj.roughness);
    glUniform1f(glGetUniformLocation(program, "uAO"), obj.ao);
    auto drawMesh = [](const Mesh &m) {
      if (m.vao && m.count) {
        glBindVertexArray(m.vao);
        glDrawElements(GL_TRIANGLES, m.count, GL_UNSIGNED_INT, nullptr);
      }
    };
    if (obj.isModel && obj.modelId >= 0 && obj.modelId < (int)models.size()) {
      for (const auto &m : models[obj.modelId].meshes)
        drawMesh(m);
    } else if (obj.primitiveType == (int)PrimitiveType::Terrain) {
      // Terrain is a two-sided heightfield. Keep it visible from either
      // side while the winding/normals are being handled by the mesh.
      const GLboolean cullingWasEnabled = glIsEnabled(GL_CULL_FACE);
      glDisable(GL_CULL_FACE);
      drawMesh(terrainMesh);
      if (cullingWasEnabled)
        glEnable(GL_CULL_FACE);
    } else {
      drawMesh(PrimitiveMesh(obj.primitiveType));
    }
  }
  if (gWorldSettings.enabled) {
    glUniform1f(glGetUniformLocation(program, "uMetallic"), 0.0f);
    glUniform1f(glGetUniformLocation(program, "uRoughness"), 0.9f);
    glUniform1f(glGetUniformLocation(program, "uAO"), 1.0f);
    glUniform1f(glGetUniformLocation(program, "uUseVertexColor"), 1.0f);
    for (const WorldTerrainChunk &chunk : gWorldChunks) {
      const glm::mat4 model =
          glm::translate(glm::mat4(1.0f), chunk.worldOrigin);
      glUniformMatrix4fv(glGetUniformLocation(program, "uModel"), 1, GL_FALSE,
                         glm::value_ptr(model));
      glUniform3f(glGetUniformLocation(program, "uColor"), 1.0f, 1.0f, 1.0f);
      chunk.mesh.Draw();
    }
    glUniform1f(glGetUniformLocation(program, "uUseVertexColor"), 0.0f);
    glUniform1f(glGetUniformLocation(program, "uMetallic"), 0.0f);
    glUniform1f(glGetUniformLocation(program, "uRoughness"), 0.85f);
    for (const WorldObjectInstance &object : gWorldObjects) {
      glm::mat4 model = glm::translate(glm::mat4(1.0f), object.position);
      model = glm::rotate(model, object.rotationY, glm::vec3(0, 1, 0));
      model = glm::scale(model, object.scale);
      glUniformMatrix4fv(glGetUniformLocation(program, "uModel"), 1, GL_FALSE,
                         glm::value_ptr(model));
      glUniform3fv(glGetUniformLocation(program, "uColor"), 1,
                   glm::value_ptr(object.color));
      if (object.objectType == "Tree") {
        glm::mat4 trunk = glm::translate(
            glm::mat4(1.0f),
            object.position + glm::vec3(0, object.scale.y * 0.45f, 0));
        trunk = glm::rotate(trunk, object.rotationY, glm::vec3(0, 1, 0));
        trunk = glm::scale(trunk, object.scale * glm::vec3(0.28f, 1.2f, 0.28f));
        glUniformMatrix4fv(glGetUniformLocation(program, "uModel"), 1, GL_FALSE,
                           glm::value_ptr(trunk));
        glUniform3f(glGetUniformLocation(program, "uColor"), 0.28f, 0.15f,
                    0.07f);
        if (cube.vao && cube.count) {
          glBindVertexArray(cube.vao);
          glDrawElements(GL_TRIANGLES, cube.count, GL_UNSIGNED_INT, nullptr);
        }
        glm::mat4 crown = glm::translate(
            glm::mat4(1.0f),
            object.position + glm::vec3(0, object.scale.y * 1.25f, 0));
        crown = glm::rotate(crown, object.rotationY, glm::vec3(0, 1, 0));
        crown = glm::scale(crown, object.scale * glm::vec3(1.5f, 1.35f, 1.5f));
        glUniformMatrix4fv(glGetUniformLocation(program, "uModel"), 1, GL_FALSE,
                           glm::value_ptr(crown));
        glUniform3fv(glGetUniformLocation(program, "uColor"), 1,
                     glm::value_ptr(object.color));
        if (cube.vao && cube.count) {
          glBindVertexArray(cube.vao);
          glDrawElements(GL_TRIANGLES, cube.count, GL_UNSIGNED_INT, nullptr);
        }
      } else if (object.objectType == "Grass") {
        glm::mat4 blade = glm::translate(
            glm::mat4(1.0f),
            object.position + glm::vec3(0, object.scale.y * 0.25f, 0));
        blade = glm::rotate(blade, object.rotationY, glm::vec3(0, 1, 0));
        blade =
            glm::scale(blade, object.scale * glm::vec3(0.22f, 0.75f, 0.22f));
        glUniformMatrix4fv(glGetUniformLocation(program, "uModel"), 1, GL_FALSE,
                           glm::value_ptr(blade));
        if (cube.vao && cube.count) {
          glBindVertexArray(cube.vao);
          glDrawElements(GL_TRIANGLES, cube.count, GL_UNSIGNED_INT, nullptr);
        }
      } else if (cube.vao && cube.count) {
        glBindVertexArray(cube.vao);
        glDrawElements(GL_TRIANGLES, cube.count, GL_UNSIGNED_INT, nullptr);
      }
    }
  }

  // Projectiles are independent physics objects, not raycast trails.
  for (const auto &projectile : s.projectiles) {
    glm::mat4 model = glm::translate(glm::mat4(1.0f), projectile.position);
    model = glm::scale(model, glm::vec3(projectile.radius * 2.0f));
    glUniformMatrix4fv(glGetUniformLocation(program, "uModel"), 1, GL_FALSE,
                       glm::value_ptr(model));
    const glm::vec3 projectileColor(1.0f, 0.34f, 0.08f);
    glUniform3fv(glGetUniformLocation(program, "uColor"), 1,
                 glm::value_ptr(projectileColor));
    if (cube.vao && cube.count) {
      glBindVertexArray(cube.vao);
      glDrawElements(GL_TRIANGLES, cube.count, GL_UNSIGNED_INT, nullptr);
    }
  }
  // Render the stylised Pulse Orbs as small glowing-looking spheres.
  for (const auto &orb : s.gameplay.pulseOrbs) {
    glm::mat4 model = glm::translate(glm::mat4(1.0f), orb.position);
    model = glm::scale(model, glm::vec3(0.30f));
    glUniformMatrix4fv(glGetUniformLocation(program, "uModel"), 1, GL_FALSE,
                       glm::value_ptr(model));
    const glm::vec3 orbColor(0.18f, 0.88f, 1.0f);
    glUniform3fv(glGetUniformLocation(program, "uColor"), 1,
                 glm::value_ptr(orbColor));
    if (sphereMesh.vao && sphereMesh.count) {
      glBindVertexArray(sphereMesh.vao);
      glDrawElements(GL_TRIANGLES, sphereMesh.count, GL_UNSIGNED_INT, nullptr);
    }
  }
  if (s.gameplay.grappleActive) {
    const glm::vec3 delta = s.gameplay.grappleAnchor - eye;
    const float len = glm::length(delta);
    if (len > 0.001f) {
      const glm::quat q = glm::rotation(glm::vec3(0, 0, 1), delta / len);
      glm::mat4 model =
          glm::translate(glm::mat4(1.0f),
                         (eye + s.gameplay.grappleAnchor) * 0.5f) *
          glm::toMat4(q);
      model = glm::scale(model, glm::vec3(0.035f, 0.035f, len));
      glUniformMatrix4fv(glGetUniformLocation(program, "uModel"), 1, GL_FALSE,
                         glm::value_ptr(model));
      const glm::vec3 tetherColor(0.12f, 0.92f, 1.0f);
      glUniform3fv(glGetUniformLocation(program, "uColor"), 1,
                   glm::value_ptr(tetherColor));
      if (cube.vao && cube.count) {
        glBindVertexArray(cube.vao);
        glDrawElements(GL_TRIANGLES, cube.count, GL_UNSIGNED_INT, nullptr);
      }
    }
  }
  // Render trail segments as thin cubes aligned between their points.
  for (const auto &trail : s.trails) {
    if (!trail.active || trail.points.size() < 2)
      continue;
    for (size_t i = 1; i < trail.points.size(); ++i) {
      const glm::vec3 a = trail.points[i - 1].position,
                      b = trail.points[i].position;
      const glm::vec3 delta = b - a;
      const float len = glm::length(delta);
      if (len < 0.0001f)
        continue;
      const glm::quat q = glm::rotation(glm::vec3(0, 0, 1), delta / len);
      glm::mat4 model =
          glm::translate(glm::mat4(1), (a + b) * .5f) * glm::toMat4(q);
      model = glm::scale(model,
                         glm::vec3(std::max(.01f, trail.settings.width),
                                   std::max(.01f, trail.settings.width), len));
      glUniformMatrix4fv(glGetUniformLocation(program, "uModel"), 1, GL_FALSE,
                         glm::value_ptr(model));
      const float f = (float)i / (float)(trail.points.size() - 1);
      const glm::vec3 color = glm::mix(
          glm::vec3(trail.settings.startColor.r, trail.settings.startColor.g,
                    trail.settings.startColor.b),
          glm::vec3(trail.settings.endColor.r, trail.settings.endColor.g,
                    trail.settings.endColor.b),
          f);
      glUniform3fv(glGetUniformLocation(program, "uColor"), 1,
                   glm::value_ptr(color));
      if (cube.vao && cube.count) {
        glBindVertexArray(cube.vao);
        glDrawElements(GL_TRIANGLES, cube.count, GL_UNSIGNED_INT, nullptr);
      }
    }
  }
  glBindVertexArray(0);
  glUseProgram(0);
  if (!oldDepth)
    glDisable(GL_DEPTH_TEST);
  if (oldCull)
    glEnable(GL_CULL_FACE);
  else
    glDisable(GL_CULL_FACE);
  if (oldScissor)
    glEnable(GL_SCISSOR_TEST);
  glBindFramebuffer(GL_FRAMEBUFFER, (GLuint)oldFbo);
  glViewport(oldVp[0], oldVp[1], oldVp[2], oldVp[3]);
}
} // namespace Foundation3DDetail
using namespace Foundation3DDetail;

// Physics for the actual Studio/Object3D scene. The legacy SceneObject solver
// remains intact; this bridge gives the visible editor objects their own
// bodies.
static double gStudioPhysicsAccumulator = 0.0;
static float gStudioGravity = 9.81f;
static glm::vec3 StudioColliderHalfExtents(const Object3D &o) {
  // Primitive meshes are authored in a +/-0.5 unit cube. Scale therefore
  // represents full dimensions, not collider half-extents.
  glm::vec3 local = glm::max(glm::abs(o.scale) * 0.5f, glm::vec3(0.0125f));
  if (o.primitiveType == (int)PrimitiveType::Plane ||
      o.primitiveType == (int)PrimitiveType::Terrain)
    local.y = 0.0125f;

  glm::mat4 rotation(1.0f);
  rotation =
      glm::rotate(rotation, glm::radians(o.rotation.x), glm::vec3(1, 0, 0));
  rotation =
      glm::rotate(rotation, glm::radians(o.rotation.y), glm::vec3(0, 1, 0));
  rotation =
      glm::rotate(rotation, glm::radians(o.rotation.z), glm::vec3(0, 0, 1));
  const glm::mat3 r(rotation);
  return glm::vec3(std::abs(r[0][0]) * local.x + std::abs(r[1][0]) * local.y +
                       std::abs(r[2][0]) * local.z,
                   std::abs(r[0][1]) * local.x + std::abs(r[1][1]) * local.y +
                       std::abs(r[2][1]) * local.z,
                   std::abs(r[0][2]) * local.x + std::abs(r[1][2]) * local.y +
                       std::abs(r[2][2]) * local.z);
}

struct StudioContact {
  glm::vec3 normal{0.0f}; // points from A toward B
  float penetration = 0.0f;
};

static bool StudioSphere(const Object3D &o) {
  return !o.isModel && o.primitiveType == (int)PrimitiveType::Sphere;
}

static float StudioSphereRadius(const Object3D &o) {
  return 0.5f * std::max({std::abs(o.scale.x), std::abs(o.scale.y),
                          std::abs(o.scale.z)});
}

static bool StudioSphereBoxContact(const Object3D &sphere, const Object3D &box,
                                   StudioContact &contact) {
  const glm::vec3 half = StudioColliderHalfExtents(box);
  const glm::vec3 relative = sphere.position - box.position;
  const glm::vec3 closest = glm::clamp(relative, -half, half);
  const glm::vec3 fromBox = relative - closest;
  const float distance2 = glm::dot(fromBox, fromBox);
  const float radius = StudioSphereRadius(sphere);
  if (distance2 > radius * radius)
    return false;

  if (distance2 > 1e-10f) {
    const float distance = std::sqrt(distance2);
    // Contact normal is A -> B. Here A is the sphere.
    contact.normal = -fromBox / distance;
    contact.penetration = radius - distance;
    return true;
  }

  // Sphere centre is inside the box. Push it toward the nearest face.
  const glm::vec3 faceDistance = half - glm::abs(relative);
  int axis = 0;
  if (faceDistance.y < faceDistance.x)
    axis = 1;
  if (faceDistance.z < faceDistance[axis])
    axis = 2;
  glm::vec3 outward(0.0f);
  outward[axis] = relative[axis] >= 0.0f ? 1.0f : -1.0f;
  contact.normal = -outward;
  contact.penetration = radius + std::max(0.0f, faceDistance[axis]);
  return true;
}

static bool StudioCollide(const Object3D &a, const Object3D &b,
                          StudioContact &contact) {
  const bool sphereA = StudioSphere(a);
  const bool sphereB = StudioSphere(b);
  if (sphereA && sphereB) {
    const glm::vec3 delta = b.position - a.position;
    const float distance2 = glm::dot(delta, delta);
    const float radii = StudioSphereRadius(a) + StudioSphereRadius(b);
    if (distance2 >= radii * radii)
      return false;
    const float distance = std::sqrt(std::max(distance2, 1e-12f));
    contact.normal = distance > 1e-6f ? delta / distance : glm::vec3(0, 1, 0);
    contact.penetration = radii - distance;
    return true;
  }
  if (sphereA)
    return StudioSphereBoxContact(a, b, contact);
  if (sphereB) {
    if (!StudioSphereBoxContact(b, a, contact))
      return false;
    contact.normal = -contact.normal;
    return true;
  }

  const glm::vec3 ha = StudioColliderHalfExtents(a);
  const glm::vec3 hb = StudioColliderHalfExtents(b);
  const glm::vec3 delta = b.position - a.position;
  const glm::vec3 overlap = ha + hb - glm::abs(delta);
  if (overlap.x <= 0.0f || overlap.y <= 0.0f || overlap.z <= 0.0f)
    return false;
  int axis = 0;
  if (overlap.y < overlap.x)
    axis = 1;
  if (overlap.z < overlap[axis])
    axis = 2;
  contact.normal = glm::vec3(0.0f);
  contact.normal[axis] = delta[axis] >= 0.0f ? 1.0f : -1.0f;
  contact.penetration = overlap[axis];
  return true;
}

static void StudioPhysicsStep(Studio &s, float dt) {
  for (auto &o : s.objects) {
    auto &body = o.physics;
    body.grounded = false;
    if (o.isCamera || o.isLight || !o.parentName.empty() || !body.enabled ||
        body.isKinematic) {
      body.force = glm::vec3(0.0f);
      continue;
    }
    const float mass = std::max(0.01f, body.mass);
    if (body.useGravity)
      body.velocity.y -=
          gStudioGravity * std::clamp(body.gravityScale, 0.0f, 20.0f) * dt;
    body.velocity += (body.force / mass) * dt;
    body.force = glm::vec3(0.0f);
    body.velocity *= std::exp(-std::max(0.0f, body.linearDamping) * dt);
    o.position += body.velocity * dt;
  }

  // Heightfield contact for the generated Studio terrain. The rendered
  // terrain and the physics surface use the same deterministic height function.
  for (Object3D &object : s.objects) {
    if (!object.colliderEnabled || !object.physics.enabled ||
        object.physics.isKinematic ||
        object.primitiveType == (int)PrimitiveType::Terrain)
      continue;
    for (const Object3D &terrain : s.objects) {
      if ((!terrain.visible && !gWorldSettings.enabled) ||
          terrain.primitiveType != (int)PrimitiveType::Terrain)
        continue;
      const float localX = object.position.x - terrain.position.x;
      const float localZ = object.position.z - terrain.position.z;
      if (!gWorldSettings.enabled &&
          (std::abs(localX) > 48.0f || std::abs(localZ) > 48.0f))
        continue;
      const float surface =
          gWorldSettings.enabled
              ? GetWorldTerrainHeight(object.position.x, object.position.z)
              : terrain.position.y + TerrainHeight(localX, localZ);
      const glm::vec3 half = StudioColliderHalfExtents(object);
      const float bottom = object.position.y - half.y;
      if (bottom >= surface)
        continue;
      const float e = 0.04f;
      const float dx = gWorldSettings.enabled
                           ? (GetWorldTerrainHeight(object.position.x + e,
                                                    object.position.z) -
                              GetWorldTerrainHeight(object.position.x - e,
                                                    object.position.z)) /
                                 (2.0f * e)
                           : (TerrainHeight(localX + e, localZ) -
                              TerrainHeight(localX - e, localZ)) /
                                 (2.0f * e);
      const float dz = gWorldSettings.enabled
                           ? (GetWorldTerrainHeight(object.position.x,
                                                    object.position.z + e) -
                              GetWorldTerrainHeight(object.position.x,
                                                    object.position.z - e)) /
                                 (2.0f * e)
                           : (TerrainHeight(localX, localZ + e) -
                              TerrainHeight(localX, localZ - e)) /
                                 (2.0f * e);
      const glm::vec3 normal = glm::normalize(glm::vec3(-dx, 1.0f, -dz));
      object.position.y += surface - bottom;
      const float intoSurface = glm::dot(object.physics.velocity, normal);
      if (intoSurface < 0.0f) {
        object.physics.velocity -=
            normal * ((1.0f + object.physics.restitution) * intoSurface);
        const glm::vec3 tangent =
            object.physics.velocity -
            normal * glm::dot(object.physics.velocity, normal);
        object.physics.velocity -=
            tangent *
            std::clamp(object.physics.friction * dt * 8.0f, 0.0f, 1.0f);
      }
      if (normal.y > 0.55f)
        object.physics.grounded = true;
    }
  }

  // Sequential impulse solver. Four passes settle stacks without making
  // the editor's simple primitive collider system excessively expensive.
  constexpr float positionalCorrection = 0.80f;
  constexpr float penetrationSlop = 0.001f;
  for (int iteration = 0; iteration < 6; ++iteration) {
    for (size_t i = 0; i < s.objects.size(); ++i) {
      for (size_t j = i + 1; j < s.objects.size(); ++j) {
        Object3D &a = s.objects[i];
        Object3D &b = s.objects[j];
        if (!a.colliderEnabled || !b.colliderEnabled)
          continue;
        const bool dynamicA = a.physics.enabled && !a.physics.isKinematic &&
                              a.parentName.empty() && !a.isCamera && !a.isLight;
        const bool dynamicB = b.physics.enabled && !b.physics.isKinematic &&
                              b.parentName.empty() && !b.isCamera && !b.isLight;
        if (!dynamicA && !dynamicB)
          continue;

        StudioContact contact;
        if (!StudioCollide(a, b, contact))
          continue;
        const float invMassA =
            dynamicA ? 1.0f / std::max(0.01f, a.physics.mass) : 0.0f;
        const float invMassB =
            dynamicB ? 1.0f / std::max(0.01f, b.physics.mass) : 0.0f;
        const float inverseMassSum = invMassA + invMassB;
        if (inverseMassSum <= 0.0f)
          continue;

        const float correction =
            std::max(contact.penetration - penetrationSlop, 0.0f) *
            positionalCorrection / inverseMassSum;
        if (dynamicA)
          a.position -= contact.normal * (correction * invMassA);
        if (dynamicB)
          b.position += contact.normal * (correction * invMassB);

        const glm::vec3 relativeVelocity =
            b.physics.velocity - a.physics.velocity;
        const float normalSpeed = glm::dot(relativeVelocity, contact.normal);
        float normalImpulse = 0.0f;
        if (normalSpeed < 0.0f) {
          const float restitution =
              std::min(std::clamp(a.physics.restitution, 0.0f, 1.0f),
                       std::clamp(b.physics.restitution, 0.0f, 1.0f));
          normalImpulse = -(1.0f + restitution) * normalSpeed / inverseMassSum;
          if (dynamicA)
            a.physics.velocity -= contact.normal * (normalImpulse * invMassA);
          if (dynamicB)
            b.physics.velocity += contact.normal * (normalImpulse * invMassB);

          const glm::vec3 postVelocity =
              b.physics.velocity - a.physics.velocity;
          const glm::vec3 tangentVelocity =
              postVelocity -
              contact.normal * glm::dot(postVelocity, contact.normal);
          const float tangentSpeed = glm::length(tangentVelocity);
          if (tangentSpeed > 1e-5f) {
            const glm::vec3 tangent = tangentVelocity / tangentSpeed;
            const float friction =
                std::sqrt(std::clamp(a.physics.friction, 0.0f, 1.0f) *
                          std::clamp(b.physics.friction, 0.0f, 1.0f));
            const float frictionImpulse = std::min(
                tangentSpeed / inverseMassSum, normalImpulse * friction);
            if (dynamicA)
              a.physics.velocity += tangent * (frictionImpulse * invMassA);
            if (dynamicB)
              b.physics.velocity -= tangent * (frictionImpulse * invMassB);
          }
        }

        if (dynamicA && contact.normal.y < -0.55f &&
            a.physics.velocity.y <= 0.05f)
          a.physics.grounded = true;
        if (dynamicB && contact.normal.y > 0.55f &&
            b.physics.velocity.y <= 0.05f)
          b.physics.grounded = true;
      }
    }
  }
}

static void UpdateStudioPhysics(Studio &s, float dt) {
  constexpr double fixed = 1.0 / 120.0;
  constexpr int maxSteps = 16;
  gStudioPhysicsAccumulator =
      std::min(gStudioPhysicsAccumulator + std::clamp((double)dt, 0.0, 0.25),
               fixed * maxSteps);
  int count = 0;
  while (gStudioPhysicsAccumulator >= fixed && count < maxSteps) {
    StudioPhysicsStep(s, (float)fixed);
    gStudioPhysicsAccumulator -= fixed;
    ++count;
  }
}

bool Init(Studio &s) {
  program = Shader();
  if (!program) {
    s.Log("3D shader compilation failed");
    return false;
  }
  skyboxProgram = BuildSkyboxProgram();
  glGenVertexArrays(1, &skyboxVao);
  if (!skyboxProgram)
    s.Log("Skybox shader failed to compile; scene clear colour will be used.");
  cube = Cube();
  sphereMesh = Sphere();
  cylinderMesh = Cylinder();
  coneMesh = Cone();
  planeMesh = Plane();
  terrainMesh = TerrainMesh();
  Object3D terrain;
  terrain.name = "Terrain";
  terrain.primitiveType = (int)PrimitiveType::Terrain;
  terrain.position = {0, -0.5f, 0};
  terrain.scale = {1, 1, 1};
  terrain.color = {0.30f, 0.52f, 0.22f};
  terrain.metallic = 0.0f;
  terrain.roughness = 0.92f;
  terrain.physics.enabled = true;
  terrain.physics.isKinematic = true;
  terrain.physics.useGravity = false;
  s.objects.push_back(terrain);
  Object3D a;
  a.name = "Cube";
  a.primitiveType = (int)PrimitiveType::Cube;
  a.physics.enabled = true;
  a.physics.mass = 1.0f;
  s.objects.push_back(a);
  Object3D b;
  b.name = "Floor";
  b.position = {0, -1.5f, 0};
  b.scale = {9, .3f, 9};
  b.color = {.35f, .38f, .4f};
  b.primitiveType = (int)PrimitiveType::Cube;
  b.physics.enabled = true;
  b.physics.isKinematic = true;
  b.physics.useGravity = false;
  s.objects.push_back(b);
  s.selected3D = 0;
  return true;
}
static glm::vec2 gFirstPersonMouseDelta{0.0f};

void Event(Studio &s, const SDL_Event &event) {
  if (event.type != SDL_EVENT_MOUSE_MOTION || !s.playing || s.activeMode != 1 ||
      s.activeCamera3D < 0 ||
      s.activeCamera3D >= static_cast<int>(s.objects.size()))
    return;
  const Object3D &camera = s.objects[s.activeCamera3D];
  if (!camera.isCamera ||
      camera.camera.controller != StudioCameraController::FirstPerson)
    return;
  gFirstPersonMouseDelta += glm::vec2(event.motion.xrel, event.motion.yrel);
}
static void TickTransformAnimation(Object3D &object, float dt) {
  auto &clip = object.animation;
  if (!clip.playing || clip.keys.size() < 2)
    return;
  clip.duration = std::max(0.001f, clip.duration);
  clip.time += std::max(0.0f, dt) * std::max(0.0f, clip.speed);
  if (clip.time >= clip.duration) {
    if (clip.loop)
      clip.time = std::fmod(clip.time, clip.duration);
    else {
      clip.time = clip.duration;
      clip.playing = false;
    }
  }
  auto upper = std::upper_bound(
      clip.keys.begin(), clip.keys.end(), clip.time,
      [](float t, const TransformKeyframe3D &key) { return t < key.time; });
  if (upper == clip.keys.begin()) {
    const auto &k = clip.keys.front();
    object.position = k.position;
    object.rotation = k.rotation;
    object.scale = k.scale;
    return;
  }
  if (upper == clip.keys.end()) {
    const auto &k = clip.keys.back();
    object.position = k.position;
    object.rotation = k.rotation;
    object.scale = k.scale;
    return;
  }
  const auto &b = *upper;
  const auto &a = *(upper - 1);
  const float span = std::max(0.0001f, b.time - a.time),
              t = std::clamp((clip.time - a.time) / span, 0.0f, 1.0f);
  object.position = glm::mix(a.position, b.position, t);
  object.rotation = glm::mix(a.rotation, b.rotation, t);
  object.scale = glm::mix(a.scale, b.scale, t);
}

static int FindStudioObjectByName(const Studio &s, const std::string &name) {
  for (int i = 0; i < static_cast<int>(s.objects.size()); ++i)
    if (s.objects[i].name == name)
      return i;
  return -1;
}

static bool WouldCreateStudioHierarchyCycle(const Studio &s, int child,
                                            int parent) {
  if (child < 0 || parent < 0 || child == parent)
    return true;
  int cursor = parent;
  for (size_t guard = 0; guard <= s.objects.size(); ++guard) {
    if (cursor == child)
      return true;
    cursor = FindStudioObjectByName(s, s.objects[cursor].parentName);
    if (cursor < 0)
      return false;
  }
  return true;
}
static void CaptureStudioLocalTransform(Studio &s, int childIndex) {
  if (childIndex < 0 || childIndex >= (int)s.objects.size())
    return;
  Object3D &child = s.objects[childIndex];
  const int parentIndex = FindStudioObjectByName(s, child.parentName);
  if (parentIndex < 0) {
    child.parentName.clear();
    child.hierarchyLocalInitialized = false;
    return;
  }
  const Object3D &parent = s.objects[parentIndex];
  const glm::quat rotation = glm::quat(glm::radians(parent.rotation));
  const glm::vec3 safeScale(
      std::abs(parent.scale.x) < 0.0001f ? 1.0f : parent.scale.x,
      std::abs(parent.scale.y) < 0.0001f ? 1.0f : parent.scale.y,
      std::abs(parent.scale.z) < 0.0001f ? 1.0f : parent.scale.z);
  child.localPosition =
      (glm::inverse(rotation) * (child.position - parent.position)) / safeScale;
  child.localRotation = child.rotation - parent.rotation;
  child.localScale = child.scale / safeScale;
  child.hierarchyLocalInitialized = true;
}
static void ApplyStudioHierarchy(Studio &s) {
  for (size_t pass = 0; pass < s.objects.size(); ++pass) {
    bool changed = false;
    for (int i = 0; i < (int)s.objects.size(); ++i) {
      Object3D &child = s.objects[i];
      if (child.parentName.empty())
        continue;
      const int parentIndex = FindStudioObjectByName(s, child.parentName);
      if (parentIndex < 0 || parentIndex == i) {
        child.parentName.clear();
        continue;
      }
      if (!child.hierarchyLocalInitialized)
        CaptureStudioLocalTransform(s, i);
      const Object3D &parent = s.objects[parentIndex];
      const glm::quat rotation = glm::quat(glm::radians(parent.rotation));
      child.position =
          parent.position + rotation * (child.localPosition * parent.scale);
      child.rotation = parent.rotation + child.localRotation;
      child.scale = child.localScale * parent.scale;
      changed = true;
    }
    if (!changed)
      break;
  }
}

static void UpdateStudioCamera(Studio &s, float dt) {
  if (!s.playing)
    return;
  if (s.activeCamera3D < 0 ||
      s.activeCamera3D >= static_cast<int>(s.objects.size()) ||
      (!s.objects[s.activeCamera3D].isCamera ||
       !s.objects[s.activeCamera3D].visible)) {
    s.activeCamera3D = -1;
    for (int i = 0; i < static_cast<int>(s.objects.size()); ++i)
      if (s.objects[i].isCamera && s.objects[i].visible) {
        s.activeCamera3D = i;
        break;
      }
  }
  if (s.activeCamera3D < 0)
    return;
  Object3D &cameraObject = s.objects[s.activeCamera3D];
  auto &c = cameraObject.camera;
  const int targetIndex = FindStudioObjectByName(s, c.targetObject);
  if (c.controller != StudioCameraController::Cinematic && targetIndex < 0)
    return;
  const glm::vec3 targetPosition =
      targetIndex >= 0 ? s.objects[targetIndex].position : glm::vec3(0.0f);
  if (c.controller == StudioCameraController::FirstPerson) {
    cameraObject.position = targetPosition + glm::vec3(0.0f, c.eyeHeight, 0.0f);
  } else if (c.controller == StudioCameraController::ThirdPerson) {
    const float yawAngle = glm::radians(c.orbitYaw);
    const float pitchAngle =
        glm::radians(std::clamp(c.orbitPitch, -75.0f, 75.0f));
    const glm::vec3 orbit(std::sin(yawAngle) * std::cos(pitchAngle),
                          std::sin(pitchAngle),
                          std::cos(yawAngle) * std::cos(pitchAngle));
    const glm::vec3 wanted = targetPosition +
                             glm::vec3(0.0f, c.followHeight, 0.0f) +
                             orbit * c.followDistance;
    const float blend =
        1.0f - std::exp(-std::max(0.01f, c.smoothing) * std::max(0.0f, dt));
    cameraObject.position = glm::mix(cameraObject.position, wanted, blend);
    if (c.lookAtTarget) {
      const glm::vec3 direction =
          glm::normalize(targetPosition + glm::vec3(0.0f, c.lookHeight, 0.0f) -
                         cameraObject.position);
      if (glm::length(direction) > 0.001f) {
        cameraObject.rotation.y =
            glm::degrees(std::atan2(-direction.x, -direction.z));
        cameraObject.rotation.x =
            glm::degrees(std::asin(std::clamp(-direction.y, -1.0f, 1.0f)));
      }
    }
  } else if (c.controller == StudioCameraController::Cinematic) {
    c.pathTime = std::min(c.pathTime + std::max(0.0f, dt),
                          std::max(0.1f, c.pathDuration));
    const float linear =
        std::clamp(c.pathTime / std::max(0.1f, c.pathDuration), 0.0f, 1.0f);
    const float t = linear * linear * (3.0f - 2.0f * linear);
    cameraObject.position = glm::mix(c.pathStart, c.pathEnd, t);
    if (c.lookAtTarget && targetIndex >= 0) {
      const glm::vec3 direction =
          glm::normalize(targetPosition + glm::vec3(0.0f, c.lookHeight, 0.0f) -
                         cameraObject.position);
      if (glm::length(direction) > 0.001f) {
        cameraObject.rotation.y =
            glm::degrees(std::atan2(-direction.x, -direction.z));
        cameraObject.rotation.x =
            glm::degrees(std::asin(std::clamp(-direction.y, -1.0f, 1.0f)));
      }
    }
  }
}

void Update(Studio &s, float dt) {
  const float step = std::clamp(dt, 0.0f, 0.05f);
  ApplyStudioHierarchy(s);
  int controlledObjectIndex = s.selected3D;
  bool studioCameraFirstPerson = false;
  bool studioCameraThirdPerson = false;
  bool studioCameraManual = false;
  bool studioCameraActive = s.playing && s.activeCamera3D >= 0 &&
                            s.activeCamera3D < (int)s.objects.size() &&
                            s.objects[s.activeCamera3D].isCamera;
  if (studioCameraActive) {
    const auto &activeCamera = s.objects[s.activeCamera3D];
    studioCameraFirstPerson =
        activeCamera.camera.controller == StudioCameraController::FirstPerson;
    studioCameraThirdPerson =
        activeCamera.camera.controller == StudioCameraController::ThirdPerson;
    studioCameraManual =
        activeCamera.camera.controller == StudioCameraController::Manual;
    const int targetIndex =
        FindStudioObjectByName(s, activeCamera.camera.targetObject);
    if (targetIndex >= 0)
      controlledObjectIndex = targetIndex;
  }
  if (studioCameraManual) {
    controlledObjectIndex = -1;
  } else if (controlledObjectIndex < 0 ||
             controlledObjectIndex >= (int)s.objects.size() ||
             s.objects[controlledObjectIndex].isCamera ||
             s.objects[controlledObjectIndex].isLight) {
    controlledObjectIndex = -1;
    for (int i = 0; i < (int)s.objects.size(); ++i)
      if (!s.objects[i].isCamera && !s.objects[i].isLight &&
          s.objects[i].visible &&
          s.objects[i].primitiveType != (int)PrimitiveType::Terrain) {
        controlledObjectIndex = i;
        break;
      }
  }
  for (auto &t : s.trails) {
    for (auto &p : t.points)
      p.age += step;
    if (t.settings.mode == TrailMode::Temporary && !t.points.empty() &&
        t.points.front().age > t.settings.lifetime)
      t.active = false;
    if (t.settings.mode == TrailMode::Retractable && t.retracting &&
        t.points.size() >= 2) {
      auto &a = t.points[t.points.size() - 2].position;
      auto &b = t.points.back().position;
      glm::vec3 delta = b - a;
      float len = glm::length(delta);
      float amount = std::max(0.0f, t.settings.retractSpeed) * step;
      if (len <= amount + 0.001f)
        t.points.pop_back();
      else
        b -= delta / len * amount;
      if (t.points.size() < 2)
        t.active = false;
    }
    if (t.settings.maximumLength > 0.0f && t.points.size() >= 2) {
      float total = 0;
      for (size_t i = 1; i < t.points.size(); ++i)
        total += glm::length(t.points[i].position - t.points[i - 1].position);
      while (total > t.settings.maximumLength && t.points.size() > 2) {
        total -= glm::length(t.points[1].position - t.points[0].position);
        t.points.erase(t.points.begin());
      }
    }
  }
  s.trails.erase(
      std::remove_if(s.trails.begin(), s.trails.end(),
                     [](const TrailInstance &t) { return !t.active; }),
      s.trails.end());
  if (s.playing && studioCameraManual && studioCameraActive) {
    Object3D &cameraObject = s.objects[s.activeCamera3D];
    const float cameraYaw = glm::radians(cameraObject.rotation.y);
    const float cameraPitch = glm::radians(cameraObject.rotation.x);
    const glm::vec3 forward = glm::normalize(glm::vec3(
        -std::sin(cameraYaw) * std::cos(cameraPitch), -std::sin(cameraPitch),
        -std::cos(cameraYaw) * std::cos(cameraPitch)));
    const glm::vec3 right =
        glm::normalize(glm::cross(forward, glm::vec3(0, 1, 0)));
    glm::vec3 input(0.0f);
    if (Key3D(s.movement.forwardKey))
      input += forward;
    if (Key3D(s.movement.backwardKey))
      input -= forward;
    if (Key3D(s.movement.rightKey))
      input += right;
    if (Key3D(s.movement.leftKey))
      input -= right;
    if (Key3D("Q"))
      input.y -= 1.0f;
    if (Key3D("E"))
      input.y += 1.0f;
    if (glm::length(input) > 0.001f)
      cameraObject.position +=
          glm::normalize(input) * cameraObject.camera.moveSpeed * step;
  } else if (s.playing &&
             (s.firstPersonCamera.enabled || studioCameraFirstPerson)) {
    auto &camera = s.firstPersonCamera;
    glm::vec3 forward = CameraForward(camera);
    if (studioCameraFirstPerson && studioCameraActive) {
      const glm::vec3 rotation = s.objects[s.activeCamera3D].rotation;
      const float cameraYaw = glm::radians(rotation.y),
                  cameraPitch = glm::radians(rotation.x);
      forward = glm::normalize(glm::vec3(
          -std::sin(cameraYaw) * std::cos(cameraPitch), -std::sin(cameraPitch),
          -std::cos(cameraYaw) * std::cos(cameraPitch)));
    }
    const glm::vec3 flatForward =
        glm::normalize(glm::vec3(forward.x, 0.0f, forward.z));
    const glm::vec3 right =
        glm::normalize(glm::cross(flatForward, glm::vec3(0, 1, 0)));
    glm::vec3 input(0.0f);
    const MovementSettings *playerControls =
        controlledObjectIndex >= 0 &&
                controlledObjectIndex < (int)s.objects.size()
            ? &s.objects[controlledObjectIndex].movement
            : &s.movement;
    if (playerControls->enabled && playerControls->movementEnabled) {
      if (Key3D(playerControls->forwardKey))
        input += flatForward;
      if (Key3D(playerControls->backwardKey))
        input -= flatForward;
      if (Key3D(playerControls->rightKey))
        input += right;
      if (Key3D(playerControls->leftKey))
        input -= right;
    }
    if (glm::length(input) > 0.001f)
      input = glm::normalize(input);

    if (dashCooldownTimer > 0.0f)
      dashCooldownTimer = std::max(0.0f, dashCooldownTimer - step);
    if (controlledObjectIndex >= 0 &&
        controlledObjectIndex < (int)s.objects.size()) {
      // In first-person play mode the selected object is the player body.
      // The camera follows it, so WASD visibly moves the cube/character.
      Object3D &player = s.objects[controlledObjectIndex];
      MovementSettings &m = player.movement;
      if (m.enabled && m.dashEnabled && Key3D(m.dashKey) &&
          dashCooldownTimer <= 0.0f && glm::length(input) > 0.001f) {
        dashTimer = std::max(0.0f, m.dashDuration);
        dashCooldownTimer = std::max(0.0f, m.dashCooldown);
      }
      if (m.enabled && player.physics.enabled) {
        const float acceleration = std::max(0.1f, m.acceleration);
        const glm::vec3 desired = input * m.speed;
        const float blend = 1.0f - std::exp(-acceleration * step);
        player.physics.velocity.x +=
            (desired.x - player.physics.velocity.x) * blend;
        player.physics.velocity.z +=
            (desired.z - player.physics.velocity.z) * blend;
        if (glm::length(input) < 0.001f) {
          const float slow = std::exp(-std::max(0.1f, m.deceleration) * step);
          player.physics.velocity.x *= slow;
          player.physics.velocity.z *= slow;
        }
        if (m.enabled && m.jumpEnabled && Key3D(m.jumpKey) &&
            player.physics.grounded)
          player.physics.velocity.y = std::max(0.0f, m.jumpForce);
        if (dashTimer > 0.0f && glm::length(input) > 0.001f) {
          player.physics.velocity.x = input.x * m.dashSpeed;
          player.physics.velocity.z = input.z * m.dashSpeed;
        }
      } else if (m.enabled) {
        player.position += input * m.speed * step;
        if (dashTimer > 0.0f && glm::length(input) > 0.001f)
          player.position += input * m.dashSpeed * step;
      }
      if (dashTimer > 0.0f)
        dashTimer = std::max(0.0f, dashTimer - step);
      if (m.enabled && glm::length(input) > 0.001f && m.rotateTowardsMovement)
        player.rotation.y = glm::degrees(std::atan2(-input.x, -input.z));
      if (s.firstPersonCamera.enabled && !studioCameraFirstPerson)
        camera.position = player.position + glm::vec3(0.0f, 1.7f, 0.0f);
    } else {
      // No selected player: retain a conventional free-fly camera.
      camera.position += input * camera.moveSpeed * step;
    }
  } else if (s.playing && controlledObjectIndex >= 0 &&
             controlledObjectIndex < (int)s.objects.size()) {
    Object3D &o = s.objects[controlledObjectIndex];
    MovementSettings &m = o.movement;
    glm::vec3 input(0);
    if (m.enabled && m.movementEnabled && Key3D(m.forwardKey))
      input.z -= 1;
    if (m.enabled && m.movementEnabled && Key3D(m.backwardKey))
      input.z += 1;
    if (m.enabled && m.movementEnabled && Key3D(m.leftKey))
      input.x -= 1;
    if (m.enabled && m.movementEnabled && Key3D(m.rightKey))
      input.x += 1;
    if (m.enabled && m.cameraRelative) {
      float moveYaw = studioCameraThirdPerson && studioCameraActive
                          ? s.objects[s.activeCamera3D].camera.orbitYaw
                          : yaw;
      float a = glm::radians(moveYaw);
      glm::vec3 f(-std::sin(a), 0, -std::cos(a)),
          r(std::cos(a), 0, -std::sin(a));
      input = f * input.z + r * input.x;
    }
    if (glm::length(input) > .001f)
      input = glm::normalize(input);
    if (dashCooldownTimer > 0.0f)
      dashCooldownTimer = std::max(0.0f, dashCooldownTimer - step);
    if (m.enabled && m.dashEnabled && Key3D(m.dashKey) &&
        dashCooldownTimer <= 0.0f && glm::length(input) > .001f) {
      dashTimer = std::max(0.0f, m.dashDuration);
      dashCooldownTimer = std::max(0.0f, m.dashCooldown);
    }
    if (m.enabled && o.physics.enabled) {
      const glm::vec3 desired = input * m.speed;
      const float blend =
          1.0f - std::exp(-std::max(0.1f, m.acceleration) * step);
      o.physics.velocity.x += (desired.x - o.physics.velocity.x) * blend;
      o.physics.velocity.z += (desired.z - o.physics.velocity.z) * blend;
      if (m.enabled && m.jumpEnabled && Key3D(m.jumpKey) && o.physics.grounded)
        o.physics.velocity.y = std::max(0.0f, m.jumpForce);
      if (dashTimer > 0.0f && glm::length(input) > .001f) {
        o.physics.velocity.x = input.x * m.dashSpeed;
        o.physics.velocity.z = input.z * m.dashSpeed;
      }
    } else if (m.enabled) {
      if (glm::length(input) > .001f)
        o.position += input * m.speed * step;
      if (dashTimer > 0.0f)
        o.position += input * m.dashSpeed * step;
    }
    if (m.enabled && glm::length(input) > .001f && m.rotateTowardsMovement)
      o.rotation.y = glm::degrees(std::atan2(-input.x, -input.z));
    if (dashTimer > 0.0f)
      dashTimer = std::max(0.0f, dashTimer - step);
  }
  // Transform clips can be previewed in the editor; behaviours remain Play-mode
  // systems.
  for (auto &object : s.objects)
    TickTransformAnimation(object, step);
  if (s.playing) {
    for (auto &object : s.objects) {
      if (object.visible)
        for (auto &behaviour : object.behaviours)
          TickBehaviour3D(behaviour, object, s.objects, step);
    }
    UpdateStudioPhysics(s, step);
    UpdateStudioCamera(s, step);
    if (s.firstPersonCamera.enabled && controlledObjectIndex >= 0 &&
        controlledObjectIndex < (int)s.objects.size())
      s.firstPersonCamera.position = s.objects[controlledObjectIndex].position +
                                     glm::vec3(0.0f, 1.7f, 0.0f);
    UpdateNavigation(s, step);
  }
  // Stream the terrain from the camera actually used by the visible Studio
  // viewport, in edit mode as well as Play mode.
  EditorCamera terrainCamera;
  if (s.playing && s.activeCamera3D >= 0 &&
      s.activeCamera3D < (int)s.objects.size() &&
      s.objects[s.activeCamera3D].isCamera)
    terrainCamera.position = s.objects[s.activeCamera3D].position;
  else if (s.firstPersonCamera.enabled)
    terrainCamera.position = s.firstPersonCamera.position;
  else
    terrainCamera.position =
        target + distance * glm::vec3(std::cos(glm::radians(pitch)) *
                                          std::sin(glm::radians(yaw)),
                                      std::sin(glm::radians(pitch)),
                                      std::cos(glm::radians(pitch)) *
                                          std::cos(glm::radians(yaw)));
  UpdateInfiniteWorld(terrainCamera);
  if (s.playing && controlledObjectIndex >= 0 &&
      controlledObjectIndex < (int)s.objects.size()) {
    static bool wasPulseKey = false, wasGrappleKey = false;
    Object3D &player = s.objects[controlledObjectIndex];
    glm::vec3 forward = s.firstPersonCamera.enabled
                            ? CameraForward(s.firstPersonCamera)
                            : glm::normalize(glm::vec3(
                                  -std::sin(glm::radians(player.rotation.y)),
                                  -std::sin(glm::radians(player.rotation.x)),
                                  -std::cos(glm::radians(player.rotation.y))));
    glm::vec3 origin = s.firstPersonCamera.enabled
                           ? s.firstPersonCamera.position
                           : player.position + glm::vec3(0.0f, 1.25f, 0.0f);
    if (studioCameraActive) {
      const Object3D &activeCamera = s.objects[s.activeCamera3D];
      const float cameraYaw = glm::radians(activeCamera.rotation.y),
                  cameraPitch = glm::radians(activeCamera.rotation.x);
      forward = glm::normalize(glm::vec3(
          -std::sin(cameraYaw) * std::cos(cameraPitch), -std::sin(cameraPitch),
          -std::cos(cameraYaw) * std::cos(cameraPitch)));
      origin = activeCamera.position;
    }

    s.gameplay.blasterCooldown =
        std::max(0.0f, s.gameplay.blasterCooldown - step);
    s.gameplay.pulseCooldown = std::max(0.0f, s.gameplay.pulseCooldown - step);

    // E fires a bright, non-realistic energy pulse. Holding the key repeats
    // at a controlled arcade cadence.
    if (Key3D("E") && s.gameplay.blasterCooldown <= 0.0f) {
      Projectile3D pulse;
      pulse.owner = player.name;
      pulse.position = origin + forward * 0.85f;
      pulse.velocity = forward * 34.0f;
      pulse.radius = 0.13f;
      pulse.lifetime = 2.0f;
      pulse.damage = 20.0f;
      s.projectiles.push_back(pulse);
      s.gameplay.blasterCooldown = 0.22f;
    }

    const bool pulseKey = Key3D("G");
    if (pulseKey && !wasPulseKey && s.gameplay.pulseCooldown <= 0.0f) {
      PulseOrb3D orb;
      orb.owner = player.name;
      orb.position = origin + forward * 0.9f;
      orb.velocity = forward * 10.0f + glm::vec3(0.0f, 4.5f, 0.0f);
      s.gameplay.pulseOrbs.push_back(orb);
      s.gameplay.pulseCooldown = 2.5f;
      s.Log("Pulse Orb launched");
    }
    wasPulseKey = pulseKey;

    const bool grappleKey = Key3D("F");
    if (grappleKey && !wasGrappleKey) {
      if (s.gameplay.grappleActive) {
        s.gameplay.grappleActive = false;
        s.Log("Grapple released");
      } else {
        float bestAlong = 30.0f;
        bool found = false;
        for (const auto &candidate : s.objects) {
          if (!candidate.visible || candidate.isCamera || candidate.isLight ||
              !candidate.colliderEnabled || candidate.name == player.name)
            continue;
          const glm::vec3 to = candidate.position - origin;
          const float along = glm::dot(to, forward);
          if (along < 1.0f || along > bestAlong)
            continue;
          const glm::vec3 closest = origin + forward * along;
          const float hitRadius =
              std::max(0.8f, glm::length(glm::abs(candidate.scale)) * 0.38f);
          if (glm::length(candidate.position - closest) <= hitRadius) {
            bestAlong = along;
            s.gameplay.grappleAnchor = candidate.position;
            found = true;
          }
        }
        if (found) {
          s.gameplay.grappleActive = true;
          s.Log("Grapple latched");
        } else
          s.Log("Grapple found no anchor in range");
      }
    }
    wasGrappleKey = grappleKey;

    // The tether is a simple arcade pull toward the selected anchor.
    if (s.gameplay.grappleActive) {
      const glm::vec3 delta = s.gameplay.grappleAnchor - player.position;
      const float length = glm::length(delta);
      if (length < 1.6f)
        s.gameplay.grappleActive = false;
      else if (length > 0.001f) {
        const glm::vec3 pull = delta / length * 18.0f;
        if (player.physics.enabled)
          player.physics.velocity = pull;
        else
          player.position += pull * step;
      }
    }
  } else {
    s.gameplay.grappleActive = false;
  }

  UpdateProjectiles(s, step);

  // Pulse Orbs pop into a harmless-looking arcade shockwave after a short fuse.
  // The radius falloff and push impulse are gameplay abstractions.
  for (auto &orb : s.gameplay.pulseOrbs) {
    if (!orb.active)
      continue;
    orb.age += step;
    orb.velocity.y -= 9.8f * step;
    orb.position += orb.velocity * step;
    if (orb.age >= orb.fuse) {
      for (auto &targetObject : s.objects) {
        if (!targetObject.visible || targetObject.name == orb.owner)
          continue;
        const glm::vec3 offset = targetObject.position - orb.position;
        const float d = glm::length(offset);
        if (d >= orb.blastRadius)
          continue;
        const float falloff = 1.0f - d / orb.blastRadius;
        if (targetObject.healthEnabled) {
          targetObject.health =
              std::max(0.0f, targetObject.health - orb.damage * falloff);
        }
        if (targetObject.physics.enabled && d > 0.001f) {
          targetObject.physics.velocity += (offset / d) * (7.0f * falloff);
        }
      }
      orb.active = false;
      s.Log("Pulse Orb shockwave");
    }
  }
  s.gameplay.pulseOrbs.erase(
      std::remove_if(s.gameplay.pulseOrbs.begin(), s.gameplay.pulseOrbs.end(),
                     [](const PulseOrb3D &orb) { return !orb.active; }),
      s.gameplay.pulseOrbs.end());

  if (s.cameraFollow.enabled && !s.firstPersonCamera.enabled) {
    glm::vec3 wanted = target;
    if (!s.cameraFollow.targetObject.empty()) {
      for (const auto &o : s.objects)
        if (o.name == s.cameraFollow.targetObject) {
          wanted = o.position;
          break;
        }
    } else if (controlledObjectIndex >= 0 &&
               controlledObjectIndex < (int)s.objects.size())
      wanted = s.objects[controlledObjectIndex].position;
    wanted += s.cameraFollow.offset;
    if (s.cameraFollow.smooth) {
      float k = 1.0f - std::exp(-s.cameraFollow.followSpeed * step);
      target += (wanted - target) * k;
    } else
      target = wanted;
    distance = std::max(1.0f, s.cameraFollow.distance);
    pitch = std::clamp(glm::degrees(std::atan2(s.cameraFollow.height,
                                               std::max(.1f, distance))),
                       -80.0f, 80.0f);
  }
}

int LoadModel(Studio &s, const std::string &file) {
  Assimp::Importer importer;
  const aiScene *scene = importer.ReadFile(
      file, aiProcess_Triangulate | aiProcess_GenSmoothNormals |
                aiProcess_JoinIdenticalVertices |
                aiProcess_ImproveCacheLocality);
  if (!scene || !scene->HasMeshes()) {
    s.Log("Could not load model: " + file + " (" + importer.GetErrorString() +
          ")");
    return -1;
  }
  Model model;
  model.path = file;
  for (unsigned j = 0; j < scene->mNumMeshes; j++) {
    const aiMesh *ai = scene->mMeshes[j];
    std::vector<Vertex> v;
    std::vector<unsigned> ind;
    v.reserve(ai->mNumVertices);
    for (unsigned k = 0; k < ai->mNumVertices; k++) {
      auto p = ai->mVertices[k];
      glm::vec3 n(0, 1, 0);
      if (ai->HasNormals()) {
        auto nn = ai->mNormals[k];
        n = {nn.x, nn.y, nn.z};
      }
      v.push_back({{p.x, p.y, p.z}, n});
    }
    for (unsigned k = 0; k < ai->mNumFaces; k++) {
      const aiFace &f = ai->mFaces[k];
      if (f.mNumIndices == 3)
        for (unsigned t = 0; t < 3; t++)
          ind.push_back(f.mIndices[t]);
    }
    if (!ind.empty())
      model.meshes.push_back(Upload(v, ind));
  }
  if (model.meshes.empty()) {
    s.Log("No triangles in " + file);
    return -1;
  }
  models.push_back(std::move(model));
  Object3D object;
  object.name =
      MakeUniqueStudioObjectName(s, fs::path(file).filename().string());
  object.isModel = true;
  object.modelId = (int)models.size() - 1;
  object.position = {0, 0, 0};
  s.objects.push_back(object);
  s.selected3D = (int)s.objects.size() - 1;
  s.Log("Imported 3D model: " + file);
  return object.modelId;
}
void Draw(Studio &s) {
  static bool showUIDesigner = false;
  if (showUIDesigner)
    DrawUIEditor(s);
  ImGui::Begin("Scene");
  ImGui::TextColored(ImVec4(0.36f, 0.86f, 0.78f, 1.0f), "3D VIEWPORT");
  ImGui::SameLine();
  ImGui::TextDisabled("Build, inspect and simulate your world");
  ImGui::Separator();
  if (ImGui::Button("+ Create"))
    ImGui::OpenPopup("AddShapeTop");
  if (ImGui::BeginPopup("AddShapeTop")) {
    const PrimitiveType addTypes[] = {
        PrimitiveType::Cube, PrimitiveType::Sphere, PrimitiveType::Cylinder,
        PrimitiveType::Cone, PrimitiveType::Plane,  PrimitiveType::Terrain};
    for (PrimitiveType type : addTypes)
      if (ImGui::MenuItem(PrimitiveName(type)))
        AddPrimitive(s, (int)type, PrimitiveName(type));
    ImGui::Separator();
    if (ImGui::MenuItem("Camera Object"))
      AddCameraObject(s);
    ImGui::Separator();
    if (ImGui::MenuItem("Directional Light"))
      AddLightObject(s, StudioLightType::Directional);
    if (ImGui::MenuItem("Point Light"))
      AddLightObject(s, StudioLightType::Point);
    if (ImGui::MenuItem("Spot Light"))
      AddLightObject(s, StudioLightType::Spot);
    ImGui::EndPopup();
  }
  // Camera creation is already available in the + Create menu.
  // Keep this toolbar focused on the main editor tools.
  ImGui::SameLine();
  if (ImGui::SmallButton("UI Designer"))
    showUIDesigner = !showUIDesigner;
  ImGui::SameLine();
  if (ImGui::Button(s.firstPersonCamera.enabled ? "Exit first person"
                                                : "First person camera")) {
    s.firstPersonCamera.enabled = !s.firstPersonCamera.enabled;
    if (s.firstPersonCamera.enabled && s.selected3D >= 0 &&
        s.selected3D < (int)s.objects.size())
      s.firstPersonCamera.position =
          s.objects[s.selected3D].position + glm::vec3(0.0f, 1.7f, 0.0f);
  }
  ImGui::SameLine();
  if (ImGui::Button("Fire projectile")) {
    const glm::vec3 origin =
        s.firstPersonCamera.enabled
            ? s.firstPersonCamera.position
            : target + distance * glm::vec3(std::cos(glm::radians(pitch)) *
                                                std::sin(glm::radians(yaw)),
                                            std::sin(glm::radians(pitch)),
                                            std::cos(glm::radians(pitch)) *
                                                std::cos(glm::radians(yaw)));
    const glm::vec3 direction = s.firstPersonCamera.enabled
                                    ? CameraForward(s.firstPersonCamera)
                                    : glm::normalize(target - origin);
    FireProjectile(s, "Editor", origin, direction);
  }
  ImGui::SameLine();
  ImGui::TextDisabled(s.firstPersonCamera.enabled
                          ? "WASD move | Move mouse to look"
                          : "Right-drag orbit | Scroll zoom");
  ImGui::Separator();
  ImVec2 area = ImGui::GetContentRegionAvail();
  area.x = std::max(32.0f, area.x);
  area.y = std::max(32.0f, area.y);
  Resize((int)area.x, (int)area.y);
  Render(s);
  ImGui::Image((ImTextureID)(intptr_t)colorTex, area, ImVec2(0, 1),
               ImVec2(1, 0));
  const bool viewportHovered = ImGui::IsItemHovered();
  if (s.playing && s.gameplay.healthHud && s.selected3D >= 0 &&
      s.selected3D < (int)s.objects.size()) {
    const Object3D &player = s.objects[s.selected3D];
    if (player.healthEnabled) {
      ImDrawList *hud = ImGui::GetWindowDrawList();
      const ImVec2 p = ImGui::GetItemRectMin();
      const float maxHp = std::max(1.0f, player.maxHealth);
      const float ratio = std::clamp(player.health / maxHp, 0.0f, 1.0f);
      const ImVec2 barMin(p.x + 18.0f, p.y + 18.0f),
          barMax(p.x + 238.0f, p.y + 34.0f);
      hud->AddRectFilled(barMin, barMax, IM_COL32(12, 16, 24, 220), 5.0f);
      const ImU32 healthColor = ratio > 0.55f   ? IM_COL32(55, 220, 145, 255)
                                : ratio > 0.25f ? IM_COL32(245, 180, 55, 255)
                                                : IM_COL32(245, 65, 75, 255);
      if (ratio > 0.0f)
        hud->AddRectFilled(
            barMin, ImVec2(barMin.x + (barMax.x - barMin.x) * ratio, barMax.y),
            healthColor, 5.0f);
      hud->AddRect(barMin, barMax, IM_COL32(235, 242, 255, 210), 5.0f, 0, 1.2f);
      char hpText[96];
      std::snprintf(hpText, sizeof(hpText), "HEALTH  %d / %d",
                    (int)player.health, (int)player.maxHealth);
      hud->AddText(ImVec2(barMin.x, barMax.y + 5.0f),
                   IM_COL32(245, 248, 255, 255), hpText);
      if (ratio < 0.25f) {
        // A restrained cracked-screen warning at critical health.
        const ImU32 crack = IM_COL32(255, 55, 65, 190);
        const float w = area.x, h = area.y;
        hud->AddLine(ImVec2(p.x + 8, p.y + 8), ImVec2(p.x + 32, p.y + 34),
                     crack, 2.0f);
        hud->AddLine(ImVec2(p.x + 32, p.y + 34), ImVec2(p.x + 20, p.y + 57),
                     crack, 1.6f);
        hud->AddLine(ImVec2(p.x + w - 8, p.y + 8),
                     ImVec2(p.x + w - 34, p.y + 31), crack, 2.0f);
        hud->AddLine(ImVec2(p.x + w - 34, p.y + 31),
                     ImVec2(p.x + w - 18, p.y + 54), crack, 1.6f);
        hud->AddLine(ImVec2(p.x + 8, p.y + h - 8),
                     ImVec2(p.x + 30, p.y + h - 30), crack, 1.6f);
        hud->AddLine(ImVec2(p.x + w - 8, p.y + h - 8),
                     ImVec2(p.x + w - 30, p.y + h - 30), crack, 1.6f);
      }
    }
    ImDrawList *hud = ImGui::GetWindowDrawList();
    const ImVec2 p = ImGui::GetItemRectMin();
    hud->AddText(ImVec2(p.x + 18.0f, p.y + area.y - 25.0f),
                 IM_COL32(230, 240, 255, 220),
                 "E  Pulse Blaster     G  Pulse Orb     F  Grapple");
  }
  ImGuiIO &io = ImGui::GetIO();
  const bool hasActiveStudioCamera =
      s.playing && s.activeCamera3D >= 0 &&
      s.activeCamera3D < static_cast<int>(s.objects.size()) &&
      s.objects[s.activeCamera3D].isCamera;
  const bool activeFirstPersonCamera =
      hasActiveStudioCamera && s.objects[s.activeCamera3D].camera.controller ==
                                   StudioCameraController::FirstPerson;

  // First-person look consumes SDL relative mouse motion. This remains
  // reliable even when the cursor reaches the edge of the viewport.
  if (activeFirstPersonCamera) {
    auto &camera = s.objects[s.activeCamera3D];
    const float sensitivity =
        std::clamp(camera.camera.mouseSensitivity, 0.01f, 1.0f);
    camera.rotation.y -= gFirstPersonMouseDelta.x * sensitivity;
    camera.rotation.x =
        std::clamp(camera.rotation.x + gFirstPersonMouseDelta.y * sensitivity,
                   -89.0f, 89.0f);
    gFirstPersonMouseDelta = glm::vec2(0.0f);
  } else {
    gFirstPersonMouseDelta = glm::vec2(0.0f);
    if (viewportHovered) {
      if (hasActiveStudioCamera) {
        auto &camera = s.objects[s.activeCamera3D];
        if (ImGui::IsMouseDown(ImGuiMouseButton_Right)) {
          const float sensitivity =
              std::clamp(camera.camera.mouseSensitivity, 0.01f, 1.0f);
          if (camera.camera.controller == StudioCameraController::ThirdPerson) {
            camera.camera.orbitYaw -= io.MouseDelta.x * sensitivity;
            camera.camera.orbitPitch = std::clamp(
                camera.camera.orbitPitch + io.MouseDelta.y * sensitivity,
                -75.0f, 75.0f);
          } else {
            camera.rotation.y -= io.MouseDelta.x * sensitivity;
            camera.rotation.x =
                std::clamp(camera.rotation.x + io.MouseDelta.y * sensitivity,
                           -89.0f, 89.0f);
          }
        }
      } else if (s.firstPersonCamera.enabled) {
        auto &c = s.firstPersonCamera;
        c.yaw += io.MouseDelta.x * c.mouseSensitivity;
        c.pitch = std::clamp(c.pitch - io.MouseDelta.y * c.mouseSensitivity,
                             -89.0f, 89.0f);
      } else {
        distance = std::clamp(distance - io.MouseWheel, 1.0f, 75.0f);
        if (ImGui::IsMouseDragging(ImGuiMouseButton_Right)) {
          yaw += io.MouseDelta.x * .35f;
          pitch = std::clamp(pitch + io.MouseDelta.y * .35f, -89.0f, 89.0f);
        }
      }
    }
  }
  ImGui::End();
}
void Inspector(Studio &s) {
  if (s.selected3D < 0 || s.selected3D >= (int)s.objects.size()) {
    ImGui::TextDisabled("Select a 3D object");
    return;
  }
  auto &o = s.objects[s.selected3D];
  char name[128];
  std::snprintf(name, sizeof(name), "%s", o.name.c_str());
  const std::string previousName = o.name;
  if (ImGui::InputText("Name", name, sizeof(name))) {
    std::string requestedName = name;
    if (requestedName.empty())
      requestedName = "Object";
    if (requestedName != previousName) {
      o.name = MakeUniqueStudioObjectName(s, requestedName);
      for (auto &candidate : s.objects) {
        if (candidate.parentName == previousName)
          candidate.parentName = o.name;
        if (candidate.camera.targetObject == previousName)
          candidate.camera.targetObject = o.name;
      }
    }
  }
  bool transformChanged = false;
  transformChanged |= ImGui::DragFloat3("Position", &o.position.x, .05f);
  transformChanged |= ImGui::DragFloat3("Rotation", &o.rotation.x, .5f);
  transformChanged |=
      ImGui::DragFloat3("Scale", &o.scale.x, .05f, .01f, 100.0f);
  if (transformChanged)
    CaptureStudioLocalTransform(s, s.selected3D);
  ImGui::ColorEdit3("Albedo", &o.color.x);
  if (ImGui::CollapsingHeader("Parent / Child",
                              ImGuiTreeNodeFlags_DefaultOpen)) {
    const char *parentLabel =
        o.parentName.empty() ? "No parent (root)" : o.parentName.c_str();
    if (ImGui::BeginCombo("Parent object", parentLabel)) {
      if (ImGui::Selectable("No parent (root)", o.parentName.empty())) {
        o.parentName.clear();
        o.hierarchyLocalInitialized = false;
      }
      for (int parentIndex = 0; parentIndex < (int)s.objects.size();
           ++parentIndex) {
        if (parentIndex == s.selected3D ||
            WouldCreateStudioHierarchyCycle(s, s.selected3D, parentIndex))
          continue;
        const auto &candidate = s.objects[parentIndex];
        if (candidate.isCamera || candidate.isLight)
          continue;
        if (ImGui::Selectable(candidate.name.c_str(),
                              o.parentName == candidate.name)) {
          o.parentName = candidate.name;
          o.hierarchyLocalInitialized = false;
          CaptureStudioLocalTransform(s, s.selected3D);
        }
      }
      ImGui::EndCombo();
    }
    if (!o.parentName.empty()) {
      ImGui::TextDisabled("Child of: %s", o.parentName.c_str());
      if (ImGui::Button("Unparent")) {
        o.parentName.clear();
        o.hierarchyLocalInitialized = false;
      }
    } else
      ImGui::TextDisabled("Root object. Assign a parent to make this a child.");
  }
  if (o.isLight &&
      ImGui::CollapsingHeader("Light", ImGuiTreeNodeFlags_DefaultOpen)) {
    ImGui::Checkbox("Enabled", &o.light.enabled);
    const char *lightTypes[] = {"Directional", "Point", "Spot"};
    int lightType = (int)o.light.type;
    if (ImGui::Combo("Type", &lightType, lightTypes, IM_ARRAYSIZE(lightTypes)))
      o.light.type = (StudioLightType)lightType;
    ImGui::ColorEdit3("Colour", &o.light.color.x);
    ImGui::DragFloat("Intensity", &o.light.intensity, 0.25f, 0.0f, 500.0f);
    if (o.light.type != StudioLightType::Directional)
      ImGui::DragFloat("Range", &o.light.range, 0.25f, 0.5f, 1000.0f);
    if (o.light.type == StudioLightType::Directional ||
        o.light.type == StudioLightType::Spot) {
      ImGui::DragFloat3("Direction", &o.light.direction.x, 0.02f, -1.0f, 1.0f);
      if (glm::length(o.light.direction) < 0.001f)
        o.light.direction = glm::vec3(0, -1, 0);
    }
    if (o.light.type == StudioLightType::Spot) {
      ImGui::DragFloat("Inner cone", &o.light.innerAngle, 0.5f, 1.0f, 89.0f);
      ImGui::DragFloat("Outer cone", &o.light.outerAngle, 0.5f,
                       o.light.innerAngle, 89.9f);
      o.light.outerAngle = std::max(o.light.innerAngle, o.light.outerAngle);
    }
    ImGui::TextDisabled("One directional, one point and one spot scene light "
                        "are evaluated by this renderer.");
  }
  if (o.isCamera &&
      ImGui::CollapsingHeader("Camera", ImGuiTreeNodeFlags_DefaultOpen)) {
    ImGui::Checkbox("Enabled", &o.visible);
    ImGui::SliderFloat("Field of view", &o.camera.fieldOfView, 20.0f, 120.0f,
                       "%.1f deg");
    ImGui::DragFloat("Near clip", &o.camera.nearClip, 0.01f, 0.001f, 10.0f);
    ImGui::DragFloat("Far clip", &o.camera.farClip, 1.0f, 10.0f, 100000.0f);
    const char *modes[] = {"Manual", "First Person", "Third Person",
                           "Cinematic"};
    int mode = (int)o.camera.controller;
    if (ImGui::Combo("Controller", &mode, modes, IM_ARRAYSIZE(modes))) {
      o.camera.controller = (StudioCameraController)mode;
      o.camera.pathTime = 0.0f;
      // First-person mode is always attached to a scene object. Pick the
      // selected player when possible, otherwise the first eligible object.
      if (o.camera.controller == StudioCameraController::FirstPerson &&
          o.camera.targetObject.empty()) {
        for (const auto &candidate : s.objects) {
          if (&candidate != &o && !candidate.isCamera && !candidate.isLight &&
              candidate.primitiveType != (int)PrimitiveType::Terrain) {
            o.camera.targetObject = candidate.name;
            break;
          }
        }
      }
    }
    if (ImGui::Button("Set Active Camera")) {
      s.activeCamera3D = s.selected3D;
      o.camera.pathTime = 0.0f;
    }
    ImGui::SameLine();
    ImGui::TextDisabled(s.activeCamera3D == s.selected3D ? "ACTIVE"
                                                         : "Not active");
    if (o.camera.controller != StudioCameraController::Manual) {
      static char targetFilter[96] = {};
      ImGui::InputTextWithHint("Target search", "Search scene objects...",
                               targetFilter, sizeof(targetFilter));
      const char *targetLabel = o.camera.targetObject.empty()
                                    ? "Select target..."
                                    : o.camera.targetObject.c_str();
      if (ImGui::BeginCombo("Target object", targetLabel)) {
        const std::string filter = targetFilter;
        for (const auto &candidate : s.objects) {
          if (&candidate == &o || candidate.isCamera || candidate.isLight ||
              candidate.primitiveType == (int)PrimitiveType::Terrain)
            continue;
          if (!filter.empty() &&
              candidate.name.find(filter) == std::string::npos)
            continue;
          if (ImGui::Selectable(candidate.name.c_str(),
                                o.camera.targetObject == candidate.name))
            o.camera.targetObject = candidate.name;
        }
        ImGui::EndCombo();
      }
      ImGui::DragFloat("Move speed", &o.camera.moveSpeed, 0.1f, 0.1f, 100.0f);
      ImGui::DragFloat("Mouse sensitivity", &o.camera.mouseSensitivity, 0.005f,
                       0.01f, 1.0f, "%.3f");
      ImGui::Checkbox("Look at target", &o.camera.lookAtTarget);
      if (o.camera.controller == StudioCameraController::FirstPerson)
        ImGui::DragFloat("Eye height", &o.camera.eyeHeight, 0.05f, -2.0f, 8.0f);
      if (o.camera.controller == StudioCameraController::ThirdPerson) {
        ImGui::DragFloat("Follow distance", &o.camera.followDistance, 0.1f,
                         1.0f, 60.0f);
        ImGui::DragFloat("Follow height", &o.camera.followHeight, 0.1f, -10.0f,
                         40.0f);
        ImGui::DragFloat("Look height", &o.camera.lookHeight, 0.1f, -10.0f,
                         20.0f);
        ImGui::DragFloat("Smoothing", &o.camera.smoothing, 0.1f, 0.1f, 40.0f);
        ImGui::DragFloat("Orbit yaw", &o.camera.orbitYaw, 0.5f, -360.0f,
                         360.0f);
        ImGui::DragFloat("Orbit pitch", &o.camera.orbitPitch, 0.5f, -75.0f,
                         75.0f);
      }
      if (o.camera.controller == StudioCameraController::Cinematic) {
        ImGui::DragFloat3("Path start", &o.camera.pathStart.x, 0.1f);
        ImGui::DragFloat3("Path end", &o.camera.pathEnd.x, 0.1f);
        ImGui::DragFloat("Path duration", &o.camera.pathDuration, 0.1f, 0.1f,
                         300.0f);
        if (ImGui::Button("Restart camera path"))
          o.camera.pathTime = 0.0f;
      }
    }
  }
  if (o.primitiveType == (int)PrimitiveType::Terrain &&
      ImGui::CollapsingHeader("Infinite Terrain Settings",
                              ImGuiTreeNodeFlags_DefaultOpen)) {
    bool changed = false;
    changed |=
        ImGui::Checkbox("Infinite terrain enabled", &gWorldSettings.enabled);
    changed |= ImGui::DragFloat("Chunk width (X)", &gWorldSettings.chunkWidth,
                                0.25f, 8.0f, 256.0f);
    changed |= ImGui::DragFloat("Chunk length (Z)", &gWorldSettings.chunkLength,
                                0.25f, 8.0f, 256.0f);
    changed |= ImGui::DragInt("Chunk resolution",
                              &gWorldSettings.chunkResolution, 1.0f, 9, 129);
    changed |= ImGui::DragInt("View distance", &gWorldSettings.viewDistance,
                              1.0f, 1, 12);
    changed |= ImGui::DragFloat("Minimum height", &gWorldSettings.minimumHeight,
                                0.1f, -1000.0f, 1000.0f);
    changed |= ImGui::DragFloat("Maximum height", &gWorldSettings.maximumHeight,
                                0.1f, -1000.0f, 1000.0f);
    changed |= ImGui::DragFloat("Algorithm point spacing",
                                &gWorldSettings.pointSpacing, 0.05f, 0.05f,
                                16.0f, "%.2f");
    changed |= ImGui::DragFloat("Random range", &gWorldSettings.heightRange,
                                0.1f, 0.0f, 100.0f, "%.1f");
    changed |= ImGui::DragFloat("Terrain relief", &gWorldSettings.terrainRelief,
                                0.05f, 0.0f, 8.0f, "%.2f");
    changed |= ImGui::DragFloat("Maximum step height",
                                &gWorldSettings.maximumStepHeight, 0.05f, 0.05f,
                                10.0f, "%.2f");
    changed |=
        ImGui::DragFloat("Biome transition", &gWorldSettings.biomeTransition,
                         0.01f, 0.01f, 2.0f);
    changed |= ImGui::InputScalar("World seed", ImGuiDataType_U32,
                                  &gWorldSettings.seed);
    if (gWorldSettings.maximumHeight < gWorldSettings.minimumHeight)
      std::swap(gWorldSettings.maximumHeight, gWorldSettings.minimumHeight);
    gWorldSettings.chunkWidth =
        std::clamp(gWorldSettings.chunkWidth, 8.0f, 256.0f);
    gWorldSettings.chunkLength =
        std::clamp(gWorldSettings.chunkLength, 8.0f, 256.0f);
    gWorldSettings.chunkResolution =
        std::clamp(gWorldSettings.chunkResolution, 9, 129);
    if ((gWorldSettings.chunkResolution % 2) == 0)
      ++gWorldSettings.chunkResolution;
    gWorldSettings.viewDistance =
        std::clamp(gWorldSettings.viewDistance, 1, 12);
    gWorldSettings.startingHeight =
        (gWorldSettings.minimumHeight + gWorldSettings.maximumHeight) * 0.5f;
    gWorldSettings.heightRange =
        std::clamp(gWorldSettings.heightRange, 0.0f,
                   std::max(0.0f, gWorldSettings.maximumHeight -
                                      gWorldSettings.minimumHeight));
    gWorldSettings.terrainRelief =
        std::clamp(gWorldSettings.terrainRelief, 0.0f, 8.0f);
    gWorldSettings.maximumStepHeight =
        std::clamp(gWorldSettings.maximumStepHeight, 0.05f, 10.0f);
    gWorldSettings.pointSpacing =
        std::clamp(gWorldSettings.pointSpacing, 0.05f, 16.0f);
    if (ImGui::Button("Regenerate infinite world"))
      changed = true;
    if (changed)
      gWorldNeedsRebuild = true;
    if (ImGui::TreeNode("Biome definitions")) {
      for (BiomeDefinition &biome : gBiomes) {
        if (!ImGui::TreeNode(biome.name.c_str()))
          continue;
        bool biomeChanged = false;
        biomeChanged |= ImGui::ColorEdit3("Colour minimum", &biome.colorMin.x);
        biomeChanged |= ImGui::ColorEdit3("Colour maximum", &biome.colorMax.x);
        biomeChanged |= ImGui::DragFloatRange2("Biome radius", &biome.sizeMin,
                                               &biome.sizeMax, 1.0f, 8.0f,
                                               1000.0f, "Min %.0f", "Max %.0f");
        biomeChanged |=
            ImGui::DragFloatRange2("Object spacing", &biome.objectMinDistance,
                                   &biome.objectMaxDistance, 0.25f, 0.5f,
                                   100.0f, "Min %.1f", "Max %.1f");
        biomeChanged |= ImGui::DragIntRange2(
            "Objects per chunk", &biome.minObjectsPerChunk,
            &biome.maxObjectsPerChunk, 1.0f, 0, 48, "Min %d", "Max %d");
        char spawnable[256], blocked[256];
        std::snprintf(spawnable, sizeof(spawnable), "%s",
                      biome.spawnableObjectTypes.c_str());
        std::snprintf(blocked, sizeof(blocked), "%s",
                      biome.nonSpawnableObjectTypes.c_str());
        if (ImGui::InputText("Spawnable object types", spawnable,
                             sizeof(spawnable))) {
          biome.spawnableObjectTypes = spawnable;
          biomeChanged = true;
        }
        if (ImGui::InputText("Blocked object types", blocked,
                             sizeof(blocked))) {
          biome.nonSpawnableObjectTypes = blocked;
          biomeChanged = true;
        }
        biome.minObjectsPerChunk = std::clamp(biome.minObjectsPerChunk, 0, 48);
        biome.maxObjectsPerChunk =
            std::clamp(biome.maxObjectsPerChunk, biome.minObjectsPerChunk, 48);
        biome.sizeMin = std::max(8.0f, biome.sizeMin);
        biome.sizeMax = std::max(biome.sizeMin + 1.0f, biome.sizeMax);
        biome.objectMinDistance = std::max(0.5f, biome.objectMinDistance);
        biome.objectMaxDistance =
            std::max(biome.objectMinDistance + 0.1f, biome.objectMaxDistance);
        if (biomeChanged)
          gWorldNeedsRebuild = true;
        ImGui::TreePop();
      }
      ImGui::TreePop();
    }
    ImGui::TextDisabled(
        "Directional influence terrain: NPRT cross, rotated L averages, and "
        "three-point boundary influence. Global origin is (0, 0).");
  }
  if (ImGui::CollapsingHeader("Gameplay Components",
                              ImGuiTreeNodeFlags_DefaultOpen)) {
    ImGui::Checkbox("Damageable / has health", &o.healthEnabled);
    if (o.healthEnabled) {
      ImGui::DragFloat("Maximum health", &o.maxHealth, 1.0f, 1.0f, 10000.0f);
      o.health = std::clamp(o.health, 0.0f, std::max(1.0f, o.maxHealth));
      ImGui::SliderFloat("Current health", &o.health, 0.0f,
                         std::max(1.0f, o.maxHealth));
    }
    ImGui::Separator();
    ImGui::Checkbox("Show gameplay health HUD", &s.gameplay.healthHud);
    ImGui::TextWrapped(
        "Play controls: E = Pulse Blaster, G = Pulse Orb, F = Grapple.");
    ImGui::TextDisabled("These are stylised arcade abilities, not realistic "
                        "weapon simulations.");
  }
  if (ImGui::CollapsingHeader("3D Transform Animation",
                              ImGuiTreeNodeFlags_DefaultOpen)) {
    auto &clip = o.animation;
    char clipName[96];
    std::snprintf(clipName, sizeof(clipName), "%s", clip.name.c_str());
    if (ImGui::InputText("Clip name", clipName, sizeof(clipName)))
      clip.name = clipName;
    ImGui::DragFloat("Duration (seconds)", &clip.duration, .05f, .05f, 600.0f);
    ImGui::DragFloat("Playback speed", &clip.speed, .02f, 0.0f, 8.0f);
    ImGui::Checkbox("Loop animation", &clip.loop);
    ImGui::Text("Keyframes: %zu", clip.keys.size());
    if (ImGui::Button("Add keyframe at current time")) {
      TransformKeyframe3D key;
      key.time = std::clamp(clip.time, 0.0f, std::max(.001f, clip.duration));
      key.position = o.position;
      key.rotation = o.rotation;
      key.scale = o.scale;
      auto it = std::lower_bound(
          clip.keys.begin(), clip.keys.end(), key.time,
          [](const TransformKeyframe3D &k, float t) { return k.time < t; });
      if (it != clip.keys.end() && std::abs(it->time - key.time) < .001f)
        *it = key;
      else
        clip.keys.insert(it, key);
      std::sort(clip.keys.begin(), clip.keys.end(),
                [](const auto &a, const auto &b) { return a.time < b.time; });
    }
    ImGui::SameLine();
    if (ImGui::Button("Add end keyframe")) {
      TransformKeyframe3D key;
      key.time = std::max(.05f, clip.duration);
      key.position = o.position;
      key.rotation = o.rotation;
      key.scale = o.scale;
      clip.keys.push_back(key);
      std::sort(clip.keys.begin(), clip.keys.end(),
                [](const auto &a, const auto &b) { return a.time < b.time; });
    }
    if (ImGui::Button(clip.playing ? "Pause clip" : "Play clip")) {
      if (clip.keys.size() >= 2) {
        if (!clip.playing && clip.time >= clip.duration)
          clip.time = 0.0f;
        clip.playing = !clip.playing;
      }
    }
    ImGui::SameLine();
    if (ImGui::Button("Stop / rewind")) {
      clip.playing = false;
      clip.time = 0.0f;
    }
    ImGui::SliderFloat("Timeline", &clip.time, 0.0f,
                       std::max(.05f, clip.duration), "%.2f s");
    if (ImGui::Button("Capture current transform at timeline")) {
      TransformKeyframe3D key{clip.time, o.position, o.rotation, o.scale};
      auto it = std::lower_bound(
          clip.keys.begin(), clip.keys.end(), key.time,
          [](const TransformKeyframe3D &k, float t) { return k.time < t; });
      if (it != clip.keys.end() && std::abs(it->time - key.time) < .001f)
        *it = key;
      else
        clip.keys.insert(it, key);
    }
    ImGui::SameLine();
    if (ImGui::Button("Clear keyframes")) {
      clip.keys.clear();
      clip.playing = false;
      clip.time = 0.0f;
    }
    for (size_t i = 0; i < clip.keys.size(); ++i) {
      ImGui::PushID((int)i);
      ImGui::Text("Key %zu  %.2fs", i + 1, clip.keys[i].time);
      ImGui::SameLine();
      if (ImGui::SmallButton("Delete")) {
        clip.keys.erase(clip.keys.begin() + i);
        ImGui::PopID();
        break;
      }
      ImGui::PopID();
    }
    ImGui::TextDisabled("Transform clips animate position, rotation and scale. "
                        "Skeletal/bone animation is not yet imported.");
  }
  if (ImGui::CollapsingHeader("PBR Material", ImGuiTreeNodeFlags_DefaultOpen)) {
    ImGui::SliderFloat("Metallic", &o.metallic, 0.0f, 1.0f);
    ImGui::SliderFloat("Roughness", &o.roughness, 0.045f, 1.0f);
    ImGui::SliderFloat("Ambient occlusion", &o.ao, 0.0f, 1.0f);
    ImGui::TextDisabled("Cook-Torrance BRDF / GGX distribution");
  }
  if (ImGui::CollapsingHeader("Scene Lighting")) {
    auto &light = s.lighting;
    ImGui::DragFloat3("Sun direction", &light.sunDirection.x, .02f);
    if (glm::length(light.sunDirection) < .001f)
      light.sunDirection = {0.4f, 1.0f, .3f};
    ImGui::ColorEdit3("Sun colour", &light.sunColor.x);
    ImGui::DragFloat("Sun intensity", &light.sunStrength, .02f, 0.0f, 20.0f);
    ImGui::DragFloat3("Point light position", &light.pointPosition.x, .05f);
    ImGui::ColorEdit3("Point light colour", &light.pointColor.x);
    ImGui::DragFloat("Point light intensity", &light.pointStrength, .1f, 0.0f,
                     500.0f);
    ImGui::DragFloat("Ambient intensity", &light.ambientStrength, .01f, 0.0f,
                     3.0f);
  }
  if (!o.isModel) {
    int primitive = std::clamp(o.primitiveType, 0, 5);
    const char *names[] = {"Cube", "Sphere", "Cylinder",
                           "Cone", "Plane",  "Terrain"};
    if (ImGui::Combo("Shape", &primitive, names, 6))
      o.primitiveType = primitive;
  }
  ImGui::Checkbox("Visible", &o.visible);
  if (ImGui::CollapsingHeader("3D Rigidbody", ImGuiTreeNodeFlags_DefaultOpen)) {
    ImGui::DragFloat("World gravity (m/s^2)", &gStudioGravity, .05f, 0.0f,
                     100.0f);
    ImGui::Checkbox("Enable physics", &o.physics.enabled);
    ImGui::Checkbox("Kinematic / static", &o.physics.isKinematic);
    ImGui::Checkbox("Use gravity", &o.physics.useGravity);
    ImGui::Checkbox("Collider enabled", &o.colliderEnabled);
    ImGui::DragFloat("Mass (kg)", &o.physics.mass, .05f, .01f, 10000.0f);
    ImGui::DragFloat("Gravity scale", &o.physics.gravityScale, .02f, 0.0f,
                     20.0f);
    ImGui::DragFloat("Friction", &o.physics.friction, .01f, 0.0f, 1.0f);
    ImGui::DragFloat("Restitution", &o.physics.restitution, .01f, 0.0f, 1.0f);
    ImGui::DragFloat("Linear damping", &o.physics.linearDamping, .01f, 0.0f,
                     10.0f);
    ImGui::DragFloat3("Velocity", &o.physics.velocity.x, .05f);
    ImGui::DragFloat3("Accumulated force", &o.physics.force.x, .1f);
    ImGui::Text("Grounded: %s", o.physics.grounded ? "Yes" : "No");
    if (ImGui::Button("Clear velocity and forces")) {
      o.physics.velocity = glm::vec3(0.0f);
      o.physics.force = glm::vec3(0.0f);
    }
  }
  if (ImGui::CollapsingHeader("Tags")) {
    static char tag[96] = "";
    ImGui::InputText("New tag", tag, sizeof(tag));
    ImGui::SameLine();
    if (ImGui::Button("Add tag") && tag[0]) {
      o.tags.Add(tag);
      tag[0] = 0;
    }
    for (auto it = o.tags.values.begin(); it != o.tags.values.end();) {
      ImGui::PushID(it->c_str());
      ImGui::TextUnformatted(it->c_str());
      ImGui::SameLine();
      if (ImGui::SmallButton("x"))
        it = o.tags.values.erase(it);
      else
        ++it;
      ImGui::PopID();
    }
  }
  if (ImGui::CollapsingHeader("Camera Follow")) {
    auto &c = s.cameraFollow;
    ImGui::Checkbox("Enable camera follow", &c.enabled);
    char targetName[96];
    std::snprintf(targetName, sizeof(targetName), "%s", c.targetObject.c_str());
    if (ImGui::InputText("Follow target", targetName, sizeof(targetName)))
      c.targetObject = targetName;
    ImGui::Checkbox("Smooth follow", &c.smooth);
    ImGui::Checkbox("Look at target", &c.lookAtTarget);
    ImGui::DragFloat("Follow speed", &c.followSpeed, .1f, .1f, 30);
    ImGui::DragFloat("Distance", &c.distance, .1f, 1, 100);
    ImGui::DragFloat("Height", &c.height, .1f, -20, 50);
    ImGui::DragFloat("Look height", &c.lookHeight, .1f, -10, 20);
    ImGui::DragFloat3("Offset", &c.offset.x, .1f);
  }
  if (ImGui::CollapsingHeader("Movement Controls",
                              ImGuiTreeNodeFlags_DefaultOpen)) {
    Engine2D::DrawMovementControls(o.movement);
    ImGui::DragFloat("Acceleration", &o.movement.acceleration, .5f, 0, 100);
    ImGui::DragFloat("Deceleration", &o.movement.deceleration, .5f, 0, 100);
    ImGui::DragFloat("Jump force", &o.movement.jumpForce, .1f, 0, 100);
    ImGui::Checkbox("Camera-relative movement", &o.movement.cameraRelative);
    ImGui::Checkbox("Rotate towards movement",
                    &o.movement.rotateTowardsMovement);
  }
  if (ImGui::CollapsingHeader("A* Navigation")) {
    auto &nav = o.navigation;
    ImGui::Checkbox("Enable navigation", &nav.enabled);
    ImGui::DragFloat("Navigation speed", &nav.speed, .1f, .1f, 50.0f);
    ImGui::DragFloat("Agent radius", &nav.agentRadius, .02f, .05f, 3.0f);
    ImGui::DragFloat("Arrival tolerance", &nav.tolerance, .01f, .02f, 2.0f);
    ImGui::Checkbox("Loop waypoints", &nav.loop);
    static glm::vec3 waypointInput{0, 0, 0};
    ImGui::DragFloat3("Waypoint coordinates", &waypointInput.x, .1f);
    if (ImGui::Button("Add waypoint")) {
      nav.waypoints.push_back(waypointInput);
      nav.recalculate = true;
    }
    ImGui::SameLine();
    if (ImGui::Button("Use object position")) {
      nav.waypoints.push_back(o.position);
      nav.recalculate = true;
    }
    if (ImGui::Button("Start / recalculate route")) {
      if (!nav.waypoints.empty()) {
        nav.enabled = true;
        nav.waypointIndex = 0;
        nav.path.clear();
        nav.recalculate = true;
      }
    }
    ImGui::SameLine();
    if (ImGui::Button("Clear route")) {
      nav.waypoints.clear();
      nav.path.clear();
      nav.waypointIndex = nav.pathIndex = 0;
      nav.enabled = false;
      nav.recalculate = true;
    }
    for (size_t wi = 0; wi < nav.waypoints.size(); ++wi) {
      ImGui::PushID((int)wi);
      ImGui::Text("%zu: %.2f, %.2f, %.2f", wi + 1, nav.waypoints[wi].x,
                  nav.waypoints[wi].y, nav.waypoints[wi].z);
      ImGui::SameLine();
      if (ImGui::SmallButton("Remove")) {
        nav.waypoints.erase(nav.waypoints.begin() + wi);
        nav.recalculate = true;
        ImGui::PopID();
        break;
      }
      ImGui::PopID();
    }
  }
  std::vector<std::string> behaviourTargets3D;
  behaviourTargets3D.reserve(s.objects.size());
  for (const auto &candidate : s.objects)
    if (candidate.name != o.name)
      behaviourTargets3D.push_back(candidate.name);
  DrawBehaviourComponents(o.behaviours, false, behaviourTargets3D);
  if (ImGui::Button("Remove object")) {
    const std::string removedName = o.name;
    for (auto &child : s.objects)
      if (child.parentName == removedName) {
        child.parentName.clear();
        child.hierarchyLocalInitialized = false;
      }
    const int removedIndex = s.selected3D;
    if (s.activeCamera3D == removedIndex)
      s.activeCamera3D = -1;
    else if (s.activeCamera3D > removedIndex)
      --s.activeCamera3D;
    s.objects.erase(s.objects.begin() + removedIndex);
    s.selected3D = -1;
  }
}
bool SetDestination(Studio &s, const std::string &objectName,
                    const glm::vec3 &destination) {
  for (auto &o : s.objects)
    if (o.name == objectName) {
      o.navigation.waypoints.assign(1, destination);
      o.navigation.waypointIndex = 0;
      o.navigation.path.clear();
      o.navigation.pathIndex = 0;
      o.navigation.recalculate = true;
      o.navigation.enabled = true;
      return true;
    }
  s.Log("A*: object not found: " + objectName);
  return false;
}
bool SetWaypoints(Studio &s, const std::string &objectName,
                  const std::vector<glm::vec3> &points, bool loop) {
  for (auto &o : s.objects)
    if (o.name == objectName) {
      o.navigation.waypoints = points;
      o.navigation.waypointIndex = 0;
      o.navigation.path.clear();
      o.navigation.pathIndex = 0;
      o.navigation.recalculate = true;
      o.navigation.loop = loop;
      o.navigation.enabled = !points.empty();
      return true;
    }
  s.Log("A*: object not found: " + objectName);
  return false;
}
bool FireProjectile(Studio &s, const std::string &owner,
                    const glm::vec3 &origin, const glm::vec3 &direction,
                    float speed, float radius, float lifetime) {
  if (glm::length(direction) < 0.0001f || speed <= 0.0f || radius <= 0.0f ||
      lifetime <= 0.0f)
    return false;
  Projectile3D p;
  p.owner = owner;
  p.position = origin;
  p.velocity = glm::normalize(direction) * speed;
  p.radius = radius;
  p.lifetime = lifetime;
  s.projectiles.push_back(std::move(p));
  return true;
}

void Shutdown(Studio &) {
  for (auto &m : models)
    for (auto &mesh : m.meshes)
      DestroyMesh(mesh);
  models.clear();
  DestroyMesh(cube);
  DestroyMesh(sphereMesh);
  DestroyMesh(cylinderMesh);
  DestroyMesh(coneMesh);
  DestroyMesh(planeMesh);
  DestroyMesh(terrainMesh);
  if (program)
    glDeleteProgram(program);
  if (skyboxProgram)
    glDeleteProgram(skyboxProgram);
  if (skyboxVao)
    glDeleteVertexArrays(1, &skyboxVao);
  skyboxProgram = skyboxVao = 0;
  if (depthBuffer)
    glDeleteRenderbuffers(1, &depthBuffer);
  if (colorTex)
    glDeleteTextures(1, &colorTex);
  if (fbo)
    glDeleteFramebuffers(1, &fbo);
  program = fbo = colorTex = depthBuffer = 0;
  width = height = 0;
}
} // namespace Engine3D

// ===== ORIGINAL FILE: assetviewer.cpp =====

namespace Assets {
namespace FoundationAssetsDetail {
std::vector<fs::path> files;
std::unordered_map<std::string, GLuint> textures;
int chosen = -1;
float refreshTimer = 0;
Sprite gifPreview;
std::string gifPreviewPath;

char search[128]{};
std::string Lower(std::string s) {
  for (char &c : s)
    c = (char)std::tolower((unsigned char)c);
  return s;
}
bool IsImage(const std::string &e) {
  return e == ".png" || e == ".jpg" || e == ".jpeg" || e == ".bmp" ||
         e == ".tga" || e == ".gif";
}
bool IsModel(const std::string &e) {
  return e == ".obj" || e == ".fbx" || e == ".gltf" || e == ".glb" ||
         e == ".dae" || e == ".stl" || e == ".ply" || e == ".3ds";
}
void Scan(const Studio &s) {
  std::error_code ec;
  files.clear();
  if (!fs::exists(s.assetFolder, ec))
    return;
  fs::recursive_directory_iterator it(
      s.assetFolder, fs::directory_options::skip_permission_denied, ec),
      end;
  for (; it != end && !ec; it.increment(ec)) {
    if (it->is_regular_file(ec))
      files.push_back(it->path());
    if (files.size() >= 2500)
      break;
  }
  std::sort(files.begin(), files.end());
  if (chosen >= (int)files.size())
    chosen = -1;
}
static GLuint UploadRGBAFrame(int w, int h,
                              const std::vector<GifByteType> &rgba) {
  GLuint id = 0;
  glGenTextures(1, &id);
  glBindTexture(GL_TEXTURE_2D, id);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               rgba.data());
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glBindTexture(GL_TEXTURE_2D, 0);
  return id;
}
static bool LoadGifFrames(Studio &s, const std::string &path, Sprite &sprite) {
  int error = 0;
  GifFileType *gif = DGifOpenFileName(path.c_str(), &error);
  if (!gif) {
    s.Log("GIF open failed: " + path);
    return false;
  }
  if (DGifSlurp(gif) != GIF_OK || gif->ImageCount <= 0 || gif->SWidth <= 0 ||
      gif->SHeight <= 0) {
    s.Log("GIF decode failed: " + path);
    DGifCloseFile(gif, &error);
    return false;
  }
  const int w = gif->SWidth, h = gif->SHeight;
  std::vector<GifByteType> canvas((size_t)w * h * 4, 0);
  std::vector<GifByteType> restore;
  int previousDisposal = DISPOSAL_UNSPECIFIED;
  int previousLeft = 0, previousTop = 0, previousWidth = 0, previousHeight = 0;
  for (int fi = 0; fi < gif->ImageCount; ++fi) {
    if (fi > 0 && previousDisposal == DISPOSE_BACKGROUND) {
      for (int y = previousTop; y < previousTop + previousHeight; ++y)
        for (int x = previousLeft; x < previousLeft + previousWidth; ++x) {
          size_t at = ((size_t)y * w + x) * 4;
          canvas[at] = canvas[at + 1] = canvas[at + 2] = canvas[at + 3] = 0;
        }
    } else if (fi > 0 && previousDisposal == DISPOSE_PREVIOUS &&
               !restore.empty())
      canvas = restore;
    SavedImage &frame = gif->SavedImages[fi];
    GraphicsControlBlock gcb{};
    if (DGifSavedExtensionToGCB(gif, fi, &gcb) != GIF_OK) {
      gcb.DelayTime = 10;
      gcb.TransparentColor = NO_TRANSPARENT_COLOR;
      gcb.DisposalMode = DISPOSAL_UNSPECIFIED;
    }
    if (gcb.DisposalMode == DISPOSE_PREVIOUS)
      restore = canvas;
    else
      restore.clear();
    const int left = frame.ImageDesc.Left, top = frame.ImageDesc.Top,
              fw = frame.ImageDesc.Width, fh = frame.ImageDesc.Height;
    ColorMapObject *map =
        frame.ImageDesc.ColorMap ? frame.ImageDesc.ColorMap : gif->SColorMap;
    if (!map)
      continue;
    for (int y = 0; y < fh; ++y)
      for (int x = 0; x < fw; ++x) {
        int dx = left + x, dy = top + y;
        if (dx < 0 || dy < 0 || dx >= w || dy >= h)
          continue;
        int index = frame.RasterBits[(size_t)y * fw + x];
        if (index == gcb.TransparentColor || index < 0 ||
            index >= map->ColorCount)
          continue;
        const GifColorType &c = map->Colors[index];
        size_t at = ((size_t)dy * w + dx) * 4;
        canvas[at] = c.Red;
        canvas[at + 1] = c.Green;
        canvas[at + 2] = c.Blue;
        canvas[at + 3] = 255;
      }
    GLuint texture = UploadRGBAFrame(w, h, canvas);
    if (texture) {
      sprite.gifFrames.push_back(texture);
      sprite.gifFrameDurations.push_back(
          std::max(0.02f, (float)gcb.DelayTime / 100.0f));
    }
    previousDisposal = gcb.DisposalMode;
    previousLeft = left;
    previousTop = top;
    previousWidth = fw;
    previousHeight = fh;
  }
  DGifCloseFile(gif, &error);
  if (sprite.gifFrames.empty())
    return false;
  sprite.texture = sprite.gifFrames.front();
  sprite.texturePath = path;
  return true;
}

void OpenAsset(Studio &s, const fs::path &p) {
  std::string ext = Lower(p.extension().string()), name = p.filename().string();
  if (IsImage(ext)) {
    Sprite o;
    o.name = name;
    o.size = {160, 120};
    o.color = {1, 1, 1, 1};
    if (ext == ".gif") {
      if (!LoadGifFrames(s, p.string(), o))
        return;
    } else {
      GLuint t = LoadTexture(s, p.string());
      if (!t)
        return;
      o.texture = t;
      o.texturePath = p.string();
    }
    s.sprites.push_back(std::move(o));
    s.selected2D = (int)s.sprites.size() - 1;
    s.activeMode = 0;
    s.Log(ext == ".gif" ? "Added animated GIF to 2D scene: " + name
                        : "Added image to 2D scene: " + name);
  } else if (IsModel(ext)) {
    if (Engine3D::LoadModel(s, p.string()) >= 0)
      s.activeMode = 1;
  } else {
    s.Log("Asset exists (no importer yet): " + name);
  }
}
} // namespace FoundationAssetsDetail
using namespace FoundationAssetsDetail;

bool Init(Studio &s) {
  std::error_code ec;
  fs::create_directories(s.assetFolder, ec);
  if (ec) {
    s.Log("Asset directory error: " + ec.message());
    return false;
  }
  Scan(s);
  s.Log("Asset browser: " + fs::absolute(s.assetFolder).string());
  return true;
}
void Update(Studio &s, float dt) {
  refreshTimer += dt;
  if (refreshTimer > 3.0f) {
    Scan(s);
    refreshTimer = 0;
  }
  if (gifPreview.gifPlaying && gifPreview.gifFrames.size() > 1) {
    gifPreview.gifElapsed += std::min(dt, 0.05f);
    int safety = 0;
    while (safety++ < 64 &&
           gifPreview.gifFrame < gifPreview.gifFrameDurations.size() &&
           gifPreview.gifElapsed >=
               std::max(0.02f,
                        gifPreview.gifFrameDurations[gifPreview.gifFrame])) {
      gifPreview.gifElapsed -=
          std::max(0.02f, gifPreview.gifFrameDurations[gifPreview.gifFrame]);
      if (gifPreview.gifFrame + 1 < gifPreview.gifFrames.size())
        ++gifPreview.gifFrame;
      else if (gifPreview.gifLoop)
        gifPreview.gifFrame = 0;
      else {
        gifPreview.gifPlaying = false;
        break;
      }
      gifPreview.texture = gifPreview.gifFrames[gifPreview.gifFrame];
    }
  }
}
GLuint LoadTexture(Studio &s, const std::string &path) {
  auto it = textures.find(path);
  if (it != textures.end())
    return it->second;
  int w = 0, h = 0, ch = 0;
  stbi_set_flip_vertically_on_load(false);
  unsigned char *pixels = stbi_load(path.c_str(), &w, &h, &ch, 4);
  if (!pixels || w <= 0 || h <= 0) {
    s.Log("Image load failed: " + path);
    if (pixels)
      stbi_image_free(pixels);
    return 0;
  }
  GLuint id = 0;
  glGenTextures(1, &id);
  glBindTexture(GL_TEXTURE_2D, id);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               pixels);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                  GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glGenerateMipmap(GL_TEXTURE_2D);
  glBindTexture(GL_TEXTURE_2D, 0);
  stbi_image_free(pixels);
  textures[path] = id;
  return id;
}
void AcceptDrop(Studio &s, const char *path) {
  if (!path || !*path)
    return;
  std::error_code ec;
  fs::path from(path);
  if (!fs::is_regular_file(from, ec))
    return;
  fs::path dst = fs::path(s.assetFolder) / from.filename();
  if (fs::equivalent(from, dst, ec)) {
    Scan(s);
    return;
  }
  ec.clear();
  fs::copy_file(from, dst, fs::copy_options::overwrite_existing, ec);
  if (ec) {
    s.Log("Import failed: " + ec.message());
    return;
  }
  s.Log("Copied asset: " + dst.string());
  Scan(s);
}
void Draw(Studio &s) {
  ImGui::Begin("Assets");
  ImGui::TextWrapped("Folder: %s",
                     fs::absolute(s.assetFolder).string().c_str());
  if (ImGui::Button("Refresh"))
    Scan(s);
  ImGui::SameLine();
  ImGui::SetNextItemWidth(220);
  ImGui::InputTextWithHint("##assetsearch", "Search assets...", search,
                           sizeof(search));
  ImGui::Separator();
  ImGui::BeginChild("##assetlist", ImVec2(0, -170), true);
  const std::string filter = Lower(search);
  for (size_t i = 0; i < files.size(); i++) {
    const fs::path &p = files[i];
    std::string e = Lower(p.extension().string());
    const std::string label = p.lexically_relative(s.assetFolder).string();
    if (!filter.empty() && Lower(label).find(filter) == std::string::npos)
      continue;
    const std::string kind = (e == ".gif") ? "[ANIM SPRITE] "
                             : IsImage(e)  ? "[TEXTURE] "
                             : IsModel(e)  ? "[3D MODEL] "
                                           : "[FILE] ";
    if (ImGui::Selectable((kind + label).c_str(), chosen == (int)i))
      chosen = (int)i;
    if (ImGui::IsItemHovered() &&
        ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
      OpenAsset(s, p);
  }
  ImGui::EndChild();
  if (chosen >= 0 && chosen < (int)files.size()) {
    const fs::path selected = files[chosen];
    const std::string ext = Lower(selected.extension().string());
    if (ext != ".gif" && !gifPreviewPath.empty()) {
      for (GLuint texture : gifPreview.gifFrames)
        if (texture)
          glDeleteTextures(1, &texture);
      gifPreview = Sprite{};
      gifPreviewPath.clear();
    }
    ImGui::Separator();
    ImGui::Text("%s", selected.filename().string().c_str());
    if (ext == ".gif") {
      if (gifPreviewPath != selected.string()) {
        for (GLuint texture : gifPreview.gifFrames)
          if (texture)
            glDeleteTextures(1, &texture);
        gifPreview = Sprite{};
        gifPreview.name = selected.filename().string();
        gifPreviewPath = selected.string();
        LoadGifFrames(s, gifPreviewPath, gifPreview);
      }
      if (!gifPreview.gifFrames.empty()) {
        ImGui::TextColored(ImVec4(0.35f, 0.85f, 0.55f, 1.0f),
                           "Animated Sprite Asset");
        ImGui::Image(static_cast<ImTextureID>(
                         static_cast<uintptr_t>(gifPreview.texture)),
                     ImVec2(112, 84), ImVec2(0, 1), ImVec2(1, 0));
        ImGui::SameLine();
        ImGui::BeginGroup();
        ImGui::Text("Frames: %zu", gifPreview.gifFrames.size());
        ImGui::Text("Frame: %zu / %zu", gifPreview.gifFrame + 1,
                    gifPreview.gifFrames.size());
        ImGui::Checkbox("Preview playback", &gifPreview.gifPlaying);
        ImGui::Checkbox("Loop preview", &gifPreview.gifLoop);
        if (ImGui::SmallButton("Restart preview")) {
          gifPreview.gifFrame = 0;
          gifPreview.gifElapsed = 0;
          gifPreview.gifPlaying = true;
          gifPreview.texture = gifPreview.gifFrames.front();
        }
        ImGui::EndGroup();
      } else
        ImGui::TextDisabled("Could not decode this GIF. Check the GIF file and "
                            "giflib installation.");
      if (ImGui::Button("Create Animated Sprite in 2D Scene", ImVec2(-1, 28)))
        OpenAsset(s, selected);
    } else if (IsImage(ext)) {
      ImGui::TextDisabled("Texture asset");
      if (ImGui::Button("Create Sprite in 2D Scene", ImVec2(-1, 28)))
        OpenAsset(s, selected);
    } else if (IsModel(ext)) {
      ImGui::TextDisabled("3D model asset");
      if (ImGui::Button("Import Model into 3D Scene", ImVec2(-1, 28)))
        OpenAsset(s, selected);
    } else {
      ImGui::TextDisabled(
          "File asset. No importer is registered for this extension yet.");
    }
  } else
    ImGui::TextDisabled("Select an asset to preview or import it. GIFs are "
                        "shown as Animated Sprite assets.");
  ImGui::End();
}
void Shutdown(Studio &) {
  for (auto &p : textures)
    if (p.second)
      glDeleteTextures(1, &p.second);
  for (GLuint texture : gifPreview.gifFrames)
    if (texture)
      glDeleteTextures(1, &texture);
  gifPreview = Sprite{};
  gifPreviewPath.clear();
  textures.clear();
  files.clear();
  chosen = -1;
}
} // namespace Assets