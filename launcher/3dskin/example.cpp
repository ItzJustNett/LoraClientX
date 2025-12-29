#include "MinecraftAvatarWidget.h"
#include <QApplication>
#include <QMainWindow>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QSlider>
#include <QLabel>
#include <QFileDialog>
#include <QGroupBox>

class ExampleWindow : public QMainWindow
{
    Q_OBJECT

public:
    ExampleWindow(QWidget *parent = nullptr)
        : QMainWindow(parent)
    {
        setWindowTitle("Minecraft Avatar Widget Example");
        resize(1000, 600);

        QWidget *centralWidget = new QWidget(this);
        setCentralWidget(centralWidget);

        QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);

        // Left side: 3D viewer
        avatarWidget = new MinecraftAvatarWidget(this);
        avatarWidget->setMinimumSize(600, 600);
        mainLayout->addWidget(avatarWidget, 2);

        // Right side: Controls
        QWidget *controlsWidget = new QWidget(this);
        QVBoxLayout *controlsLayout = new QVBoxLayout(controlsWidget);

        // Skin loader button
        QPushButton *loadSkinBtn = new QPushButton("Load Skin", this);
        connect(loadSkinBtn, &QPushButton::clicked, this, &ExampleWindow::loadSkin);
        controlsLayout->addWidget(loadSkinBtn);

        // Preset poses
        QGroupBox *presetsGroup = new QGroupBox("Preset Poses", this);
        QVBoxLayout *presetsLayout = new QVBoxLayout(presetsGroup);

        QPushButton *defaultPoseBtn = new QPushButton("Default", this);
        connect(defaultPoseBtn, &QPushButton::clicked, avatarWidget, &MinecraftAvatarWidget::setDefaultPose);
        presetsLayout->addWidget(defaultPoseBtn);

        QPushButton *walkingPoseBtn = new QPushButton("Walking", this);
        connect(walkingPoseBtn, &QPushButton::clicked, [this]() {
            avatarWidget->setWalkingPose(0.25f);
        });
        presetsLayout->addWidget(walkingPoseBtn);

        QPushButton *runningPoseBtn = new QPushButton("Running", this);
        connect(runningPoseBtn, &QPushButton::clicked, [this]() {
            avatarWidget->setRunningPose(0.25f);
        });
        presetsLayout->addWidget(runningPoseBtn);

        QPushButton *wavingPoseBtn = new QPushButton("Waving", this);
        connect(wavingPoseBtn, &QPushButton::clicked, avatarWidget, &MinecraftAvatarWidget::setWavingPose);
        presetsLayout->addWidget(wavingPoseBtn);

        QPushButton *crouchingPoseBtn = new QPushButton("Crouching", this);
        connect(crouchingPoseBtn, &QPushButton::clicked, avatarWidget, &MinecraftAvatarWidget::setCrouchingPose);
        presetsLayout->addWidget(crouchingPoseBtn);

        controlsLayout->addWidget(presetsGroup);

        // Head rotation controls
        QGroupBox *headGroup = new QGroupBox("Head Rotation", this);
        QVBoxLayout *headLayout = new QVBoxLayout(headGroup);

        headLayout->addWidget(new QLabel("Pitch:"));
        QSlider *headPitchSlider = new QSlider(Qt::Horizontal, this);
        headPitchSlider->setRange(-90, 90);
        headPitchSlider->setValue(0);
        connect(headPitchSlider, &QSlider::valueChanged, [this](int value) {
            auto pose = avatarWidget->getCurrentPose();
            avatarWidget->setHeadRotation(value, pose.headYaw, pose.headRoll);
        });
        headLayout->addWidget(headPitchSlider);

        headLayout->addWidget(new QLabel("Yaw:"));
        QSlider *headYawSlider = new QSlider(Qt::Horizontal, this);
        headYawSlider->setRange(-90, 90);
        headYawSlider->setValue(0);
        connect(headYawSlider, &QSlider::valueChanged, [this](int value) {
            auto pose = avatarWidget->getCurrentPose();
            avatarWidget->setHeadRotation(pose.headPitch, value, pose.headRoll);
        });
        headLayout->addWidget(headYawSlider);

        controlsLayout->addWidget(headGroup);

        // Arm controls
        QGroupBox *armsGroup = new QGroupBox("Arms", this);
        QVBoxLayout *armsLayout = new QVBoxLayout(armsGroup);

        armsLayout->addWidget(new QLabel("Left Arm Pitch:"));
        QSlider *leftArmSlider = new QSlider(Qt::Horizontal, this);
        leftArmSlider->setRange(-180, 180);
        leftArmSlider->setValue(0);
        connect(leftArmSlider, &QSlider::valueChanged, [this](int value) {
            avatarWidget->setLeftArmRotation(value, 0, 0);
        });
        armsLayout->addWidget(leftArmSlider);

        armsLayout->addWidget(new QLabel("Right Arm Pitch:"));
        QSlider *rightArmSlider = new QSlider(Qt::Horizontal, this);
        rightArmSlider->setRange(-180, 180);
        rightArmSlider->setValue(0);
        connect(rightArmSlider, &QSlider::valueChanged, [this](int value) {
            avatarWidget->setRightArmRotation(value, 0, 0);
        });
        armsLayout->addWidget(rightArmSlider);

        controlsLayout->addWidget(armsGroup);

        // Camera controls
        QGroupBox *cameraGroup = new QGroupBox("Camera", this);
        QVBoxLayout *cameraLayout = new QVBoxLayout(cameraGroup);

        cameraLayout->addWidget(new QLabel("Distance:"));
        QSlider *cameraDistSlider = new QSlider(Qt::Horizontal, this);
        cameraDistSlider->setRange(20, 100);
        cameraDistSlider->setValue(50);
        connect(cameraDistSlider, &QSlider::valueChanged, [this](int value) {
            avatarWidget->setCameraDistance(value / 10.0f);
        });
        cameraLayout->addWidget(cameraDistSlider);

        QPushButton *resetCameraBtn = new QPushButton("Reset Camera", this);
        connect(resetCameraBtn, &QPushButton::clicked, avatarWidget, &MinecraftAvatarWidget::resetCamera);
        cameraLayout->addWidget(resetCameraBtn);

        controlsLayout->addWidget(cameraGroup);

        // Save/Load pose
        QGroupBox *saveLoadGroup = new QGroupBox("Save/Load", this);
        QVBoxLayout *saveLoadLayout = new QVBoxLayout(saveLoadGroup);

        QPushButton *savePoseBtn = new QPushButton("Save Pose (JSON)", this);
        connect(savePoseBtn, &QPushButton::clicked, this, &ExampleWindow::savePose);
        saveLoadLayout->addWidget(savePoseBtn);

        QPushButton *loadPoseBtn = new QPushButton("Load Pose (JSON)", this);
        connect(loadPoseBtn, &QPushButton::clicked, this, &ExampleWindow::loadPose);
        saveLoadLayout->addWidget(loadPoseBtn);

        controlsLayout->addWidget(saveLoadGroup);

        controlsLayout->addStretch();

        mainLayout->addWidget(controlsWidget, 1);
    }

private slots:
    void loadSkin()
    {
        QString fileName = QFileDialog::getOpenFileName(this,
            "Load Minecraft Skin", "", "PNG Images (*.png)");

        if (!fileName.isEmpty()) {
            avatarWidget->loadSkin(fileName);
        }
    }

    void savePose()
    {
        QString fileName = QFileDialog::getSaveFileName(this,
            "Save Pose", "", "JSON Files (*.json)");

        if (!fileName.isEmpty()) {
            QFile file(fileName);
            if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
                file.write(avatarWidget->poseToJson().toUtf8());
                file.close();
            }
        }
    }

    void loadPose()
    {
        QString fileName = QFileDialog::getOpenFileName(this,
            "Load Pose", "", "JSON Files (*.json)");

        if (!fileName.isEmpty()) {
            QFile file(fileName);
            if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
                QString json = file.readAll();
                avatarWidget->loadPoseFromJson(json);
                file.close();
            }
        }
    }

private:
    MinecraftAvatarWidget *avatarWidget;
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    ExampleWindow window;
    window.show();

    return app.exec();
}

#include "example.moc"
