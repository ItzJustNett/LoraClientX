#ifndef MINECRAFTMODEL_H
#define MINECRAFTMODEL_H

#include <Qt3DCore/QEntity>
#include <Qt3DCore/QTransform>
#include <Qt3DRender/QMaterial>
#include <Qt3DExtras/QCuboidMesh>
#include <Qt3DExtras/QTextureMaterial>
#include <Qt3DRender/QTexture>
#include <QImage>

class MinecraftModel : public Qt3DCore::QEntity
{
    Q_OBJECT

public:
    explicit MinecraftModel(Qt3DCore::QNode *parent = nullptr);
    ~MinecraftModel();

    // Load skin texture
    void loadSkin(const QString &skinPath);
    void setSkin(const QImage &skinImage);

    // Body part transforms (angles in degrees)
    void setHeadRotation(float pitch, float yaw, float roll);
    void setBodyRotation(float pitch, float yaw, float roll);
    void setLeftArmRotation(float pitch, float yaw, float roll);
    void setRightArmRotation(float pitch, float yaw, float roll);
    void setLeftLegRotation(float pitch, float yaw, float roll);
    void setRightLegRotation(float pitch, float yaw, float roll);

    // Get transforms for current state
    Qt3DCore::QTransform* headTransform() const { return m_headTransform; }
    Qt3DCore::QTransform* bodyTransform() const { return m_bodyTransform; }
    Qt3DCore::QTransform* leftArmTransform() const { return m_leftArmTransform; }
    Qt3DCore::QTransform* rightArmTransform() const { return m_rightArmTransform; }
    Qt3DCore::QTransform* leftLegTransform() const { return m_leftLegTransform; }
    Qt3DCore::QTransform* rightLegTransform() const { return m_rightLegTransform; }

private:
    void createBodyParts();
    void setupMaterials();
    Qt3DCore::QEntity* createBodyPart(const QVector3D &size, const QVector3D &position,
                                      const QRectF &textureRect);
    void updateTextureForPart(Qt3DCore::QEntity *part, const QRectF &uvRect);

    QImage extractTextureRegion(const QImage &skin, int x, int y, int w, int h);

    // Body part entities
    Qt3DCore::QEntity *m_head;
    Qt3DCore::QEntity *m_body;
    Qt3DCore::QEntity *m_leftArm;
    Qt3DCore::QEntity *m_rightArm;
    Qt3DCore::QEntity *m_leftLeg;
    Qt3DCore::QEntity *m_rightLeg;

    // Transforms for each body part
    Qt3DCore::QTransform *m_headTransform;
    Qt3DCore::QTransform *m_bodyTransform;
    Qt3DCore::QTransform *m_leftArmTransform;
    Qt3DCore::QTransform *m_rightArmTransform;
    Qt3DCore::QTransform *m_leftLegTransform;
    Qt3DCore::QTransform *m_rightLegTransform;

    // Materials
    QHash<Qt3DCore::QEntity*, Qt3DExtras::QTextureMaterial*> m_materials;

    // Skin texture
    QImage m_skinImage;
    Qt3DRender::QTexture2D *m_skinTexture;
};

#endif // MINECRAFTMODEL_H
