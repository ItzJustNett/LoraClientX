#include "MinecraftModel.h"
#include <Qt3DExtras/QCuboidMesh>
#include <Qt3DExtras/QPhongMaterial>
#include <Qt3DExtras/QTextureMaterial>
#include <Qt3DRender/QTextureImage>
#include <QVector3D>
#include <QtMath>

MinecraftModel::MinecraftModel(Qt3DCore::QNode *parent)
    : Qt3DCore::QEntity(parent)
    , m_skinTexture(nullptr)
{
    createBodyParts();
}

MinecraftModel::~MinecraftModel()
{
}

void MinecraftModel::createBodyParts()
{
    // Minecraft character proportions (in pixels, scaled to units)
    const float pixelScale = 0.125f; // Scale factor for Minecraft units

    // Head: 8x8x8
    m_head = new Qt3DCore::QEntity(this);
    auto headMesh = new Qt3DExtras::QCuboidMesh();
    headMesh->setXExtent(8.0f * pixelScale);
    headMesh->setYExtent(8.0f * pixelScale);
    headMesh->setZExtent(8.0f * pixelScale);
    m_head->addComponent(headMesh);

    m_headTransform = new Qt3DCore::QTransform();
    m_headTransform->setTranslation(QVector3D(0, 10.0f * pixelScale, 0));
    m_head->addComponent(m_headTransform);

    // Body: 8x12x4
    m_body = new Qt3DCore::QEntity(this);
    auto bodyMesh = new Qt3DExtras::QCuboidMesh();
    bodyMesh->setXExtent(8.0f * pixelScale);
    bodyMesh->setYExtent(12.0f * pixelScale);
    bodyMesh->setZExtent(4.0f * pixelScale);
    m_body->addComponent(bodyMesh);

    m_bodyTransform = new Qt3DCore::QTransform();
    m_bodyTransform->setTranslation(QVector3D(0, 0, 0));
    m_body->addComponent(m_bodyTransform);

    // Left Arm: 4x12x4
    m_leftArm = new Qt3DCore::QEntity(this);
    auto leftArmMesh = new Qt3DExtras::QCuboidMesh();
    leftArmMesh->setXExtent(4.0f * pixelScale);
    leftArmMesh->setYExtent(12.0f * pixelScale);
    leftArmMesh->setZExtent(4.0f * pixelScale);
    m_leftArm->addComponent(leftArmMesh);

    m_leftArmTransform = new Qt3DCore::QTransform();
    m_leftArmTransform->setTranslation(QVector3D(6.0f * pixelScale, 0, 0));
    m_leftArm->addComponent(m_leftArmTransform);

    // Right Arm: 4x12x4
    m_rightArm = new Qt3DCore::QEntity(this);
    auto rightArmMesh = new Qt3DExtras::QCuboidMesh();
    rightArmMesh->setXExtent(4.0f * pixelScale);
    rightArmMesh->setYExtent(12.0f * pixelScale);
    rightArmMesh->setZExtent(4.0f * pixelScale);
    m_rightArm->addComponent(rightArmMesh);

    m_rightArmTransform = new Qt3DCore::QTransform();
    m_rightArmTransform->setTranslation(QVector3D(-6.0f * pixelScale, 0, 0));
    m_rightArm->addComponent(m_rightArmTransform);

    // Left Leg: 4x12x4
    m_leftLeg = new Qt3DCore::QEntity(this);
    auto leftLegMesh = new Qt3DExtras::QCuboidMesh();
    leftLegMesh->setXExtent(4.0f * pixelScale);
    leftLegMesh->setYExtent(12.0f * pixelScale);
    leftLegMesh->setZExtent(4.0f * pixelScale);
    m_leftLeg->addComponent(leftLegMesh);

    m_leftLegTransform = new Qt3DCore::QTransform();
    m_leftLegTransform->setTranslation(QVector3D(2.0f * pixelScale, -12.0f * pixelScale, 0));
    m_leftLeg->addComponent(m_leftLegTransform);

    // Right Leg: 4x12x4
    m_rightLeg = new Qt3DCore::QEntity(this);
    auto rightLegMesh = new Qt3DExtras::QCuboidMesh();
    rightLegMesh->setXExtent(4.0f * pixelScale);
    rightLegMesh->setYExtent(12.0f * pixelScale);
    rightLegMesh->setZExtent(4.0f * pixelScale);
    m_rightLeg->addComponent(rightLegMesh);

    m_rightLegTransform = new Qt3DCore::QTransform();
    m_rightLegTransform->setTranslation(QVector3D(-2.0f * pixelScale, -12.0f * pixelScale, 0));
    m_rightLeg->addComponent(m_rightLegTransform);

    // Create default materials (will be replaced when skin is loaded)
    setupMaterials();
}

void MinecraftModel::setupMaterials()
{
    // Create simple colored materials for each part until skin is loaded
    auto createColorMaterial = [](const QColor &color) {
        auto material = new Qt3DExtras::QPhongMaterial();
        material->setDiffuse(color);
        material->setSpecular(QColor(50, 50, 50));
        material->setShininess(10.0f);
        return material;
    };

    m_head->addComponent(createColorMaterial(QColor(200, 150, 100)));
    m_body->addComponent(createColorMaterial(QColor(100, 100, 200)));
    m_leftArm->addComponent(createColorMaterial(QColor(200, 150, 100)));
    m_rightArm->addComponent(createColorMaterial(QColor(200, 150, 100)));
    m_leftLeg->addComponent(createColorMaterial(QColor(50, 50, 100)));
    m_rightLeg->addComponent(createColorMaterial(QColor(50, 50, 100)));
}

void MinecraftModel::loadSkin(const QString &skinPath)
{
    QImage image(skinPath);
    if (!image.isNull()) {
        setSkin(image);
    }
}

void MinecraftModel::setSkin(const QImage &skinImage)
{
    m_skinImage = skinImage;

    // Create texture from skin image
    if (!m_skinTexture) {
        m_skinTexture = new Qt3DRender::QTexture2D(this);
    }

    // Create texture image
    auto textureImage = new Qt3DRender::QTextureImage(m_skinTexture);

    // For simplicity, we'll create a basic texture material
    // In a full implementation, you'd map UV coordinates properly for each face
    auto material = new Qt3DExtras::QTextureMaterial();
    material->setTexture(m_skinTexture);

    // Apply the same material to all parts
    // Note: This is simplified. A proper implementation would extract different
    // regions of the skin for different body parts
    m_head->addComponent(material);
}

void MinecraftModel::setHeadRotation(float pitch, float yaw, float roll)
{
    QQuaternion rotation = QQuaternion::fromEulerAngles(pitch, yaw, roll);
    QVector3D currentPos = m_headTransform->translation();
    m_headTransform->setRotation(rotation);
}

void MinecraftModel::setBodyRotation(float pitch, float yaw, float roll)
{
    QQuaternion rotation = QQuaternion::fromEulerAngles(pitch, yaw, roll);
    m_bodyTransform->setRotation(rotation);
}

void MinecraftModel::setLeftArmRotation(float pitch, float yaw, float roll)
{
    QQuaternion rotation = QQuaternion::fromEulerAngles(pitch, yaw, roll);

    // Set rotation around the shoulder pivot point
    QVector3D pivotOffset(0, 6.0f * 0.125f, 0); // Top of arm
    QVector3D currentPos = m_leftArmTransform->translation();

    m_leftArmTransform->setRotation(rotation);
}

void MinecraftModel::setRightArmRotation(float pitch, float yaw, float roll)
{
    QQuaternion rotation = QQuaternion::fromEulerAngles(pitch, yaw, roll);

    QVector3D pivotOffset(0, 6.0f * 0.125f, 0);
    QVector3D currentPos = m_rightArmTransform->translation();

    m_rightArmTransform->setRotation(rotation);
}

void MinecraftModel::setLeftLegRotation(float pitch, float yaw, float roll)
{
    QQuaternion rotation = QQuaternion::fromEulerAngles(pitch, yaw, roll);
    m_leftLegTransform->setRotation(rotation);
}

void MinecraftModel::setRightLegRotation(float pitch, float yaw, float roll)
{
    QQuaternion rotation = QQuaternion::fromEulerAngles(pitch, yaw, roll);
    m_rightLegTransform->setRotation(rotation);
}

QImage MinecraftModel::extractTextureRegion(const QImage &skin, int x, int y, int w, int h)
{
    return skin.copy(x, y, w, h);
}
