# Quick Start Guide

## 5-Minute Integration

### Step 1: Add Files to Your Project

Copy these files to your project:
- `MinecraftAvatarWidget.h`
- `MinecraftAvatarWidget.cpp`
- `MinecraftModel.h`
- `MinecraftModel.cpp`

### Step 2: Update Your Build Configuration

**CMake:**
```cmake
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets 3DCore 3DRender 3DExtras)

target_sources(YourApp PRIVATE
    MinecraftAvatarWidget.cpp
    MinecraftModel.cpp
)

target_link_libraries(YourApp PRIVATE
    Qt6::3DCore
    Qt6::3DRender
    Qt6::3DExtras
)
```

**QMake (.pro file):**
```qmake
QT += 3dcore 3drender 3dextras

HEADERS += MinecraftAvatarWidget.h MinecraftModel.h
SOURCES += MinecraftAvatarWidget.cpp MinecraftModel.cpp
```

### Step 3: Use in Your Code

```cpp
#include "MinecraftAvatarWidget.h"

// In your UI setup:
MinecraftAvatarWidget *avatar = new MinecraftAvatarWidget(parent);
avatar->setFixedSize(300, 300);
avatar->loadSkin("/path/to/skin.png");
avatar->setWavingPose();

layout->addWidget(avatar);
```

## Common Use Cases

### Profile Icon (Small)
```cpp
MinecraftAvatarWidget *icon = new MinecraftAvatarWidget();
icon->setFixedSize(64, 64);
icon->loadSkin(profile.skinPath);
icon->setDefaultPose();
icon->setCameraDistance(6.0f);
```

### Main Profile Display (Large)
```cpp
MinecraftAvatarWidget *display = new MinecraftAvatarWidget();
display->setMinimumSize(400, 500);
display->loadSkin(profile.skinPath);
display->setWavingPose();
```

### Multiple Poses for Same Skin
```cpp
// Profile screen
MinecraftAvatarWidget *profileView = new MinecraftAvatarWidget();
profileView->loadSkin(skinPath);
profileView->setDefaultPose();

// Main menu
MinecraftAvatarWidget *menuView = new MinecraftAvatarWidget();
menuView->loadSkin(skinPath);  // Same skin
menuView->setWavingPose();      // Different pose

// Loading screen
MinecraftAvatarWidget *loadingView = new MinecraftAvatarWidget();
loadingView->loadSkin(skinPath);    // Same skin
loadingView->setRunningPose(0.5f);  // Different pose
```

### Save/Load Custom Poses
```cpp
// User creates a custom pose
avatar->setHeadRotation(10, 20, 0);
avatar->setRightArmRotation(-90, 0, 30);
// ... etc

// Save it
QString poseJson = avatar->poseToJson();
// Store in your profile settings (JSON, INI, database, etc.)

// Load it back later
avatar->loadPoseFromJson(poseJson);
```

### Animated Walking
```cpp
QTimer *timer = new QTimer(this);
float walkPhase = 0.0f;

connect(timer, &QTimer::timeout, [this, avatar, &walkPhase]() {
    walkPhase += 0.05f;
    if (walkPhase > 1.0f) walkPhase = 0.0f;
    avatar->setWalkingPose(walkPhase);
});

timer->start(50);  // 20 FPS
```

## API Cheat Sheet

### Loading Skins
```cpp
avatar->loadSkin("/path/to/skin.png");
avatar->setSkinFromData(byteArrayData);
```

### Preset Poses
```cpp
avatar->setDefaultPose();
avatar->setWalkingPose(0.0f);   // phase: 0.0 to 1.0
avatar->setRunningPose(0.0f);
avatar->setWavingPose();
avatar->setCrouchingPose();
```

### Manual Pose Control
```cpp
avatar->setHeadRotation(pitch, yaw, roll);       // degrees
avatar->setBodyRotation(pitch, yaw, roll);
avatar->setLeftArmRotation(pitch, yaw, roll);
avatar->setRightArmRotation(pitch, yaw, roll);
avatar->setLeftLegRotation(pitch, yaw, roll);
avatar->setRightLegRotation(pitch, yaw, roll);
```

### Camera
```cpp
avatar->setCameraDistance(5.0f);
avatar->setCameraAngle(pitch, yaw);
avatar->resetCamera();
```

### Save/Load
```cpp
QString json = avatar->poseToJson();
avatar->loadPoseFromJson(json);
```

## Troubleshooting

**Widget shows blank/black screen:**
- Make sure Qt3D modules are properly linked
- Check that OpenGL drivers are installed
- Verify skin file path is correct

**Skin doesn't load:**
- Ensure the file is a valid PNG
- Check file permissions
- Use an absolute path or verify relative path is correct

**Build errors:**
- Verify Qt version is 6.x
- Ensure 3DCore, 3DRender, 3DExtras are installed
- Check that C++17 is enabled

**Performance issues with many avatars:**
- Use `setQuality(0)` for lower quality rendering
- Implement lazy loading (only create widgets when visible)
- Consider using smaller widget sizes

## Next Steps

1. **See full examples**: Check `example.cpp` and `launcher_integration_example.cpp`
2. **Read API docs**: See `WIDGET_README.md` for complete API reference
3. **Customize**: Modify `MinecraftModel.cpp` to improve texture mapping or add accessories
4. **Extend**: Add your own preset poses or animation systems

## Support

For issues or questions:
- Check the full documentation in `WIDGET_README.md`
- Review example code in `example.cpp`
- Look at launcher integration patterns in `launcher_integration_example.cpp`
