#include "MinecraftAvatarWidget.h"
#include "MinecraftModel.h"
#include <Qt3DRender/QPointLight>
#include <Qt3DCore/QTransform>
#include <Qt3DExtras/QForwardRenderer>
#include <QVBoxLayout>
#include <QJsonDocument>
#include <QJsonObject>
#include <QtMath>

MinecraftAvatarWidget::MinecraftAvatarWidget(QWidget *parent)
    : QWidget(parent)
    , m_view(nullptr)
    , m_rootEntity(nullptr)
    , m_camera(nullptr)
    , m_cameraController(nullptr)
    , m_model(nullptr)
{
    // Create 3D view
    m_view = new Qt3DExtras::Qt3DWindow();
    m_view->defaultFrameGraph()->setClearColor(QColor(QRgb(0x4d4d4f)));

    QWidget *container = QWidget::createWindowContainer(m_view, this);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(container);
    setLayout(layout);

    // Set up the 3D scene
    setupScene();
    setupCamera();
    setupLighting();

    // Initialize with default pose
    setDefaultPose();
}

MinecraftAvatarWidget::~MinecraftAvatarWidget()
{
}

void MinecraftAvatarWidget::setupScene()
{
    // Root entity
    m_rootEntity = new Qt3DCore::QEntity();

    // Create the Minecraft character model
    m_model = new MinecraftModel(m_rootEntity);

    m_view->setRootEntity(m_rootEntity);
}

void MinecraftAvatarWidget::setupCamera()
{
    m_camera = m_view->camera();
    m_camera->lens()->setPerspectiveProjection(45.0f, 16.0f/9.0f, 0.1f, 1000.0f);
    m_camera->setPosition(QVector3D(0, 0, 5.0f));
    m_camera->setViewCenter(QVector3D(0, 0, 0));

    // Camera controller for mouse interaction
    m_cameraController = new Qt3DExtras::QOrbitCameraController(m_rootEntity);
    m_cameraController->setCamera(m_camera);
    m_cameraController->setLinearSpeed(50.0f);
    m_cameraController->setLookSpeed(180.0f);
}

void MinecraftAvatarWidget::setupLighting()
{
    // Main light
    auto lightEntity = new Qt3DCore::QEntity(m_rootEntity);
    auto light = new Qt3DRender::QPointLight(lightEntity);
    light->setColor(Qt::white);
    light->setIntensity(1.0f);

    auto lightTransform = new Qt3DCore::QTransform(lightEntity);
    lightTransform->setTranslation(QVector3D(5, 5, 5));

    lightEntity->addComponent(light);
    lightEntity->addComponent(lightTransform);

    // Fill light
    auto fillLightEntity = new Qt3DCore::QEntity(m_rootEntity);
    auto fillLight = new Qt3DRender::QPointLight(fillLightEntity);
    fillLight->setColor(Qt::white);
    fillLight->setIntensity(0.5f);

    auto fillLightTransform = new Qt3DCore::QTransform(fillLightEntity);
    fillLightTransform->setTranslation(QVector3D(-5, 3, -5));

    fillLightEntity->addComponent(fillLight);
    fillLightEntity->addComponent(fillLightTransform);
}

void MinecraftAvatarWidget::loadSkin(const QString &skinPath)
{
    if (m_model) {
        m_model->loadSkin(skinPath);
        emit skinLoaded();
    }
}

void MinecraftAvatarWidget::setSkinFromData(const QByteArray &skinData)
{
    if (m_model) {
        QImage image;
        if (image.loadFromData(skinData)) {
            m_model->setSkin(image);
            emit skinLoaded();
        }
    }
}

void MinecraftAvatarWidget::setHeadRotation(float pitch, float yaw, float roll)
{
    if (m_model) {
        m_model->setHeadRotation(pitch, yaw, roll);
        m_currentPose.headPitch = pitch;
        m_currentPose.headYaw = yaw;
        m_currentPose.headRoll = roll;
        emit poseChanged();
    }
}

void MinecraftAvatarWidget::setBodyRotation(float pitch, float yaw, float roll)
{
    if (m_model) {
        m_model->setBodyRotation(pitch, yaw, roll);
        m_currentPose.bodyPitch = pitch;
        m_currentPose.bodyYaw = yaw;
        m_currentPose.bodyRoll = roll;
        emit poseChanged();
    }
}

void MinecraftAvatarWidget::setLeftArmRotation(float pitch, float yaw, float roll)
{
    if (m_model) {
        m_model->setLeftArmRotation(pitch, yaw, roll);
        m_currentPose.leftArmPitch = pitch;
        m_currentPose.leftArmYaw = yaw;
        m_currentPose.leftArmRoll = roll;
        emit poseChanged();
    }
}

void MinecraftAvatarWidget::setRightArmRotation(float pitch, float yaw, float roll)
{
    if (m_model) {
        m_model->setRightArmRotation(pitch, yaw, roll);
        m_currentPose.rightArmPitch = pitch;
        m_currentPose.rightArmYaw = yaw;
        m_currentPose.rightArmRoll = roll;
        emit poseChanged();
    }
}

void MinecraftAvatarWidget::setLeftLegRotation(float pitch, float yaw, float roll)
{
    if (m_model) {
        m_model->setLeftLegRotation(pitch, yaw, roll);
        m_currentPose.leftLegPitch = pitch;
        m_currentPose.leftLegYaw = yaw;
        m_currentPose.leftLegRoll = roll;
        emit poseChanged();
    }
}

void MinecraftAvatarWidget::setRightLegRotation(float pitch, float yaw, float roll)
{
    if (m_model) {
        m_model->setRightLegRotation(pitch, yaw, roll);
        m_currentPose.rightLegPitch = pitch;
        m_currentPose.rightLegYaw = yaw;
        m_currentPose.rightLegRoll = roll;
        emit poseChanged();
    }
}

void MinecraftAvatarWidget::setDefaultPose()
{
    setHeadRotation(0, 0, 0);
    setBodyRotation(0, 0, 0);
    setLeftArmRotation(0, 0, 0);
    setRightArmRotation(0, 0, 0);
    setLeftLegRotation(0, 0, 0);
    setRightLegRotation(0, 0, 0);
}

void MinecraftAvatarWidget::setWalkingPose(float phase)
{
    // Animate walking motion based on phase (0.0 to 1.0)
    float angle = qSin(phase * 2.0f * M_PI) * 30.0f;

    setHeadRotation(0, 0, 0);
    setBodyRotation(0, 0, 0);
    setLeftArmRotation(-angle, 0, 0);
    setRightArmRotation(angle, 0, 0);
    setLeftLegRotation(angle, 0, 0);
    setRightLegRotation(-angle, 0, 0);
}

void MinecraftAvatarWidget::setRunningPose(float phase)
{
    float angle = qSin(phase * 2.0f * M_PI) * 45.0f;

    setHeadRotation(10, 0, 0);
    setBodyRotation(10, 0, 0);
    setLeftArmRotation(-angle - 20, 0, 0);
    setRightArmRotation(angle - 20, 0, 0);
    setLeftLegRotation(angle, 0, 0);
    setRightLegRotation(-angle, 0, 0);
}

void MinecraftAvatarWidget::setWavingPose()
{
    setHeadRotation(0, 15, 0);
    setBodyRotation(0, 0, 0);
    setLeftArmRotation(0, 0, 0);
    setRightArmRotation(-90, 0, 30);
    setLeftLegRotation(0, 0, 0);
    setRightLegRotation(0, 0, 0);
}

void MinecraftAvatarWidget::setCrouchingPose()
{
    setHeadRotation(20, 0, 0);
    setBodyRotation(20, 0, 0);
    setLeftArmRotation(20, 0, 0);
    setRightArmRotation(20, 0, 0);
    setLeftLegRotation(-40, 0, 0);
    setRightLegRotation(-40, 0, 0);
}

void MinecraftAvatarWidget::setCameraDistance(float distance)
{
    if (m_camera) {
        QVector3D direction = m_camera->position() - m_camera->viewCenter();
        direction.normalize();
        m_camera->setPosition(m_camera->viewCenter() + direction * distance);
    }
}

void MinecraftAvatarWidget::setCameraAngle(float pitch, float yaw)
{
    if (m_camera) {
        float distance = m_camera->position().distanceToPoint(m_camera->viewCenter());

        float pitchRad = qDegreesToRadians(pitch);
        float yawRad = qDegreesToRadians(yaw);

        QVector3D newPos;
        newPos.setX(distance * qCos(pitchRad) * qSin(yawRad));
        newPos.setY(distance * qSin(pitchRad));
        newPos.setZ(distance * qCos(pitchRad) * qCos(yawRad));

        m_camera->setPosition(m_camera->viewCenter() + newPos);
    }
}

void MinecraftAvatarWidget::resetCamera()
{
    if (m_camera) {
        m_camera->setPosition(QVector3D(0, 0, 5.0f));
        m_camera->setViewCenter(QVector3D(0, 0, 0));
    }
}

MinecraftAvatarWidget::Pose MinecraftAvatarWidget::getCurrentPose() const
{
    return m_currentPose;
}

void MinecraftAvatarWidget::setPose(const Pose &pose)
{
    m_currentPose = pose;

    setHeadRotation(pose.headPitch, pose.headYaw, pose.headRoll);
    setBodyRotation(pose.bodyPitch, pose.bodyYaw, pose.bodyRoll);
    setLeftArmRotation(pose.leftArmPitch, pose.leftArmYaw, pose.leftArmRoll);
    setRightArmRotation(pose.rightArmPitch, pose.rightArmYaw, pose.rightArmRoll);
    setLeftLegRotation(pose.leftLegPitch, pose.leftLegYaw, pose.leftLegRoll);
    setRightLegRotation(pose.rightLegPitch, pose.rightLegYaw, pose.rightLegRoll);
}

QString MinecraftAvatarWidget::poseToJson() const
{
    QJsonObject json;
    json["headPitch"] = m_currentPose.headPitch;
    json["headYaw"] = m_currentPose.headYaw;
    json["headRoll"] = m_currentPose.headRoll;
    json["bodyPitch"] = m_currentPose.bodyPitch;
    json["bodyYaw"] = m_currentPose.bodyYaw;
    json["bodyRoll"] = m_currentPose.bodyRoll;
    json["leftArmPitch"] = m_currentPose.leftArmPitch;
    json["leftArmYaw"] = m_currentPose.leftArmYaw;
    json["leftArmRoll"] = m_currentPose.leftArmRoll;
    json["rightArmPitch"] = m_currentPose.rightArmPitch;
    json["rightArmYaw"] = m_currentPose.rightArmYaw;
    json["rightArmRoll"] = m_currentPose.rightArmRoll;
    json["leftLegPitch"] = m_currentPose.leftLegPitch;
    json["leftLegYaw"] = m_currentPose.leftLegYaw;
    json["leftLegRoll"] = m_currentPose.leftLegRoll;
    json["rightLegPitch"] = m_currentPose.rightLegPitch;
    json["rightLegYaw"] = m_currentPose.rightLegYaw;
    json["rightLegRoll"] = m_currentPose.rightLegRoll;

    return QJsonDocument(json).toJson(QJsonDocument::Compact);
}

void MinecraftAvatarWidget::loadPoseFromJson(const QString &json)
{
    QJsonDocument doc = QJsonDocument::fromJson(json.toUtf8());
    if (!doc.isObject()) return;

    QJsonObject obj = doc.object();
    Pose pose;

    pose.headPitch = obj["headPitch"].toDouble(0);
    pose.headYaw = obj["headYaw"].toDouble(0);
    pose.headRoll = obj["headRoll"].toDouble(0);
    pose.bodyPitch = obj["bodyPitch"].toDouble(0);
    pose.bodyYaw = obj["bodyYaw"].toDouble(0);
    pose.bodyRoll = obj["bodyRoll"].toDouble(0);
    pose.leftArmPitch = obj["leftArmPitch"].toDouble(0);
    pose.leftArmYaw = obj["leftArmYaw"].toDouble(0);
    pose.leftArmRoll = obj["leftArmRoll"].toDouble(0);
    pose.rightArmPitch = obj["rightArmPitch"].toDouble(0);
    pose.rightArmYaw = obj["rightArmYaw"].toDouble(0);
    pose.rightArmRoll = obj["rightArmRoll"].toDouble(0);
    pose.leftLegPitch = obj["leftLegPitch"].toDouble(0);
    pose.leftLegYaw = obj["leftLegYaw"].toDouble(0);
    pose.leftLegRoll = obj["leftLegRoll"].toDouble(0);
    pose.rightLegPitch = obj["rightLegPitch"].toDouble(0);
    pose.rightLegYaw = obj["rightLegYaw"].toDouble(0);
    pose.rightLegRoll = obj["rightLegRoll"].toDouble(0);

    setPose(pose);
}

void MinecraftAvatarWidget::setBackgroundColor(const QColor &color)
{
    if (m_view) {
        m_view->defaultFrameGraph()->setClearColor(color);
    }
}

void MinecraftAvatarWidget::setShadowsEnabled(bool enabled)
{
    // TODO: Implement shadow rendering
}

void MinecraftAvatarWidget::setQuality(int quality)
{
    // TODO: Adjust rendering quality (antialiasing, texture filtering, etc.)
}
