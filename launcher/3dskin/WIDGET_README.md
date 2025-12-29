# Minecraft Avatar Widget for Qt

A reusable Qt3D widget for displaying Minecraft character skins in customizable poses. Perfect for Minecraft launchers where you need to show profile avatars in different positions across your UI.

## Features

- **Easy Integration**: Drop-in Qt widget that works anywhere in your application
- **API-driven**: Programmatically control pose, skin, and camera
- **Lightweight**: Pure Qt3D, no web browser overhead
- **Flexible**: Use the same widget in multiple places with different poses
- **Preset Poses**: Built-in poses for walking, running, waving, crouching
- **Custom Poses**: Full control over each body part rotation
- **Save/Load**: Export and import poses as JSON

## Building

### Requirements

- Qt 6.x with Qt3D modules
- CMake 3.16+
- C++17 compiler

### Build Instructions

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### Qt Modules Required

Add to your project's dependencies:
```cmake
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets 3DCore 3DRender 3DExtras)
```

Or in `.pro` file:
```qmake
QT += core gui widgets 3dcore 3drender 3dextras
```

## Usage in Your Minecraft Launcher

### Basic Usage - Single Profile Display

```cpp
#include "MinecraftAvatarWidget.h"

// Create widget
MinecraftAvatarWidget *avatar = new MinecraftAvatarWidget(parent);
avatar->setFixedSize(300, 300);

// Load skin for this profile
avatar->loadSkin("/path/to/profiles/player1/skin.png");

// Set a custom pose
avatar->setWavingPose();

// Add to your layout
layout->addWidget(avatar);
```

### Multiple Avatars - Different Poses Per Screen

This is perfect for your launcher where each profile appears in multiple places:

```cpp
// Profile selection screen - standing pose
MinecraftAvatarWidget *profileAvatar = new MinecraftAvatarWidget();
profileAvatar->loadSkin(profile.skinPath);
profileAvatar->setDefaultPose();
profileSelectionLayout->addWidget(profileAvatar);

// Main menu background - waving pose
MinecraftAvatarWidget *menuAvatar = new MinecraftAvatarWidget();
menuAvatar->loadSkin(profile.skinPath);  // Same skin
menuAvatar->setWavingPose();              // Different pose
menuBackgroundLayout->addWidget(menuAvatar);

// Loading screen - running pose
MinecraftAvatarWidget *loadingAvatar = new MinecraftAvatarWidget();
loadingAvatar->loadSkin(profile.skinPath);  // Same skin again
loadingAvatar->setRunningPose(0.5f);        // Different pose
loadingLayout->addWidget(loadingAvatar);
```

### Programmatic Pose Control

```cpp
MinecraftAvatarWidget *avatar = new MinecraftAvatarWidget();

// Full manual control over each body part (pitch, yaw, roll in degrees)
avatar->setHeadRotation(15, 20, 0);        // Looking up and to the side
avatar->setBodyRotation(0, 10, 0);         // Slight body turn
avatar->setLeftArmRotation(-45, 0, 10);    // Left arm raised
avatar->setRightArmRotation(30, 0, -5);    // Right arm forward
avatar->setLeftLegRotation(20, 0, 0);      // Walking motion
avatar->setRightLegRotation(-20, 0, 0);    // Walking motion

// Camera control
avatar->setCameraDistance(5.0f);           // Zoom level
avatar->setCameraAngle(20, 45);            // Pitch and yaw
```

### Save/Load Poses

```cpp
// Create a custom pose
avatar->setHeadRotation(10, 0, 0);
avatar->setRightArmRotation(-90, 0, 30);
// ... set other parts

// Save as JSON string
QString poseJson = avatar->poseToJson();
// Store this in your profile settings file

// Later, load the pose back
avatar->loadPoseFromJson(poseJson);
```

### Using Pose Presets

```cpp
MinecraftAvatarWidget *avatar = new MinecraftAvatarWidget();
avatar->loadSkin("skin.png");

// Built-in presets
avatar->setDefaultPose();              // T-pose
avatar->setWalkingPose(0.0f);          // Walking (0.0 to 1.0 animation phase)
avatar->setRunningPose(0.5f);          // Running
avatar->setWavingPose();               // Waving with right arm
avatar->setCrouchingPose();            // Crouching

// For animated walking, use a timer:
QTimer *animTimer = new QTimer(this);
float phase = 0.0f;
connect(animTimer, &QTimer::timeout, [&]() {
    phase += 0.05f;
    if (phase > 1.0f) phase = 0.0f;
    avatar->setWalkingPose(phase);
});
animTimer->start(50);  // 20 FPS animation
```

### Complete Profile Manager Example

```cpp
class ProfileManager : public QWidget
{
public:
    ProfileManager(QWidget *parent = nullptr)
        : QWidget(parent)
    {
        setupUI();
    }

    void loadProfile(const QString &profileId)
    {
        // Get profile data from your settings
        QString skinPath = getProfileSkinPath(profileId);
        QString savedPose = getProfilePose(profileId);

        // Update all avatar instances for this profile
        for (auto *avatar : allAvatarWidgets) {
            avatar->loadSkin(skinPath);

            if (!savedPose.isEmpty()) {
                avatar->loadPoseFromJson(savedPose);
            } else {
                avatar->setDefaultPose();
            }
        }
    }

    void savePose(MinecraftAvatarWidget *avatar)
    {
        QString poseJson = avatar->poseToJson();
        // Save to profile settings
        saveProfilePose(currentProfileId, poseJson);
    }

private:
    QList<MinecraftAvatarWidget*> allAvatarWidgets;
    QString currentProfileId;
};
```

## API Reference

### Loading Skins

```cpp
void loadSkin(const QString &skinPath);           // Load from file
void setSkinFromData(const QByteArray &skinData); // Load from memory
```

### Body Part Rotation

All rotations use degrees (pitch, yaw, roll):

```cpp
void setHeadRotation(float pitch, float yaw, float roll);
void setBodyRotation(float pitch, float yaw, float roll);
void setLeftArmRotation(float pitch, float yaw, float roll);
void setRightArmRotation(float pitch, float yaw, float roll);
void setLeftLegRotation(float pitch, float yaw, float roll);
void setRightLegRotation(float pitch, float yaw, float roll);
```

### Preset Poses

```cpp
void setDefaultPose();                    // T-pose
void setWalkingPose(float phase = 0.0f);  // phase: 0.0 to 1.0
void setRunningPose(float phase = 0.0f);  // phase: 0.0 to 1.0
void setWavingPose();
void setCrouchingPose();
```

### Camera Control

```cpp
void setCameraDistance(float distance);           // Zoom in/out
void setCameraAngle(float pitch, float yaw);      // Set camera angle
void resetCamera();                               // Reset to default view
```

### Pose Management

```cpp
struct Pose { ... };                    // Stores all body part rotations

Pose getCurrentPose() const;            // Get current state
void setPose(const Pose &pose);         // Restore a pose

QString poseToJson() const;             // Export as JSON
void loadPoseFromJson(const QString &json); // Import from JSON
```

### Rendering Options

```cpp
void setBackgroundColor(const QColor &color);
void setShadowsEnabled(bool enabled);
void setQuality(int quality);  // 0=low, 1=medium, 2=high
```

### Signals

```cpp
signals:
    void skinLoaded();       // Emitted when skin is loaded
    void poseChanged();      // Emitted when pose changes
```

## Integration Tips

### 1. Small Profile Icons

For small profile pictures (64x64 to 128x128):
```cpp
MinecraftAvatarWidget *icon = new MinecraftAvatarWidget();
icon->setFixedSize(64, 64);
icon->loadSkin(skinPath);
icon->setDefaultPose();
icon->setCameraDistance(6.0f);  // Zoom in for closeup
```

### 2. Full Character Display

For larger profile displays:
```cpp
MinecraftAvatarWidget *fullView = new MinecraftAvatarWidget();
fullView->setMinimumSize(400, 600);
fullView->loadSkin(skinPath);
fullView->setCameraDistance(8.0f);
```

### 3. Animated Character

```cpp
QTimer *animTimer = new QTimer(this);
float walkPhase = 0.0f;
connect(animTimer, &QTimer::timeout, [this, avatar]() {
    walkPhase = fmod(walkPhase + 0.05f, 1.0f);
    avatar->setWalkingPose(walkPhase);
});
animTimer->start(50);
```

### 4. Lazy Loading

For performance with many profiles:
```cpp
// Only create widget when visible
if (profileWidget->isVisible()) {
    if (!avatar) {
        avatar = new MinecraftAvatarWidget(profileWidget);
        avatar->loadSkin(skinPath);
        avatar->setDefaultPose();
    }
}
```

## Performance Notes

- Each widget creates its own 3D scene
- For many avatars (>10), consider lazy loading or using lower quality settings
- Qt3D uses OpenGL, ensure graphics drivers are up to date
- The widget is lightweight compared to embedding a web browser

## License

This widget is designed for integration into your Minecraft launcher project.

## Example Project

See `example.cpp` for a complete working example with UI controls for pose editing.

Build and run:
```bash
cd build
./example_app
```
