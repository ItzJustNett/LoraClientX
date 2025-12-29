#ifndef MINECRAFTAVATARWIDGET_H
#define MINECRAFTAVATARWIDGET_H

#include <QWidget>
#include <Qt3DExtras/Qt3DWindow>
#include <Qt3DCore/QEntity>
#include <Qt3DCore/QTransform>
#include <Qt3DExtras/QOrbitCameraController>
#include <Qt3DRender/QCamera>

class MinecraftModel;

class MinecraftAvatarWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MinecraftAvatarWidget(QWidget *parent = nullptr);
    ~MinecraftAvatarWidget();

    // Skin management
    void loadSkin(const QString &skinPath);
    void setSkinFromData(const QByteArray &skinData);

    // Pose control (angles in degrees)
    void setHeadRotation(float pitch, float yaw, float roll);
    void setBodyRotation(float pitch, float yaw, float roll);
    void setLeftArmRotation(float pitch, float yaw, float roll);
    void setRightArmRotation(float pitch, float yaw, float roll);
    void setLeftLegRotation(float pitch, float yaw, float roll);
    void setRightLegRotation(float pitch, float yaw, float roll);

    // Convenience methods for common poses
    void setDefaultPose();
    void setWalkingPose(float phase = 0.0f);
    void setRunningPose(float phase = 0.0f);
    void setWavingPose();
    void setCrouchingPose();

    // Camera control
    void setCameraDistance(float distance);
    void setCameraAngle(float pitch, float yaw);
    void resetCamera();

    // Pose presets (save/load)
    struct Pose {
        float headPitch, headYaw, headRoll;
        float bodyPitch, bodyYaw, bodyRoll;
        float leftArmPitch, leftArmYaw, leftArmRoll;
        float rightArmPitch, rightArmYaw, rightArmRoll;
        float leftLegPitch, leftLegYaw, leftLegRoll;
        float rightLegPitch, rightLegYaw, rightLegRoll;
    };

    Pose getCurrentPose() const;
    void setPose(const Pose &pose);

    // Serialization for saving/loading poses
    QString poseToJson() const;
    void loadPoseFromJson(const QString &json);

    // Rendering options
    void setBackgroundColor(const QColor &color);
    void setShadowsEnabled(bool enabled);
    void setQuality(int quality); // 0=low, 1=medium, 2=high

signals:
    void skinLoaded();
    void poseChanged();

private:
    void setupScene();
    void setupCamera();
    void setupLighting();

    Qt3DExtras::Qt3DWindow *m_view;
    Qt3DCore::QEntity *m_rootEntity;
    Qt3DRender::QCamera *m_camera;
    Qt3DExtras::QOrbitCameraController *m_cameraController;

    MinecraftModel *m_model;
    Pose m_currentPose;
};

#endif // MINECRAFTAVATARWIDGET_H
