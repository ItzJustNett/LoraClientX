/*
 * Example: Minecraft Launcher Integration
 *
 * This shows how to use MinecraftAvatarWidget in a typical launcher
 * where each profile has a skin and appears in multiple places with
 * different poses.
 */

#include "MinecraftAvatarWidget.h"
#include <QApplication>
#include <QMainWindow>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QListWidget>
#include <QLabel>
#include <QSettings>
#include <QDir>

// Simple profile data structure
struct Profile {
    QString id;
    QString name;
    QString skinPath;
    QString savedPose;
};

class MinecraftLauncher : public QMainWindow
{
    Q_OBJECT

public:
    MinecraftLauncher(QWidget *parent = nullptr)
        : QMainWindow(parent)
    {
        setupUI();
        loadProfiles();
    }

private:
    void setupUI()
    {
        setWindowTitle("Minecraft Launcher - Avatar Widget Example");
        resize(1200, 700);

        QWidget *centralWidget = new QWidget(this);
        setCentralWidget(centralWidget);

        QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);

        // Left sidebar: Profile list
        QWidget *sidebar = new QWidget(this);
        QVBoxLayout *sidebarLayout = new QVBoxLayout(sidebar);

        QLabel *profilesLabel = new QLabel("Profiles", this);
        profilesLabel->setStyleSheet("font-size: 16px; font-weight: bold;");
        sidebarLayout->addWidget(profilesLabel);

        profileList = new QListWidget(this);
        connect(profileList, &QListWidget::currentRowChanged,
                this, &MinecraftLauncher::onProfileSelected);
        sidebarLayout->addWidget(profileList);

        mainLayout->addWidget(sidebar, 1);

        // Center: Main profile display
        QWidget *centerPanel = new QWidget(this);
        QVBoxLayout *centerLayout = new QVBoxLayout(centerPanel);

        profileNameLabel = new QLabel("Select a profile", this);
        profileNameLabel->setStyleSheet("font-size: 24px; font-weight: bold;");
        profileNameLabel->setAlignment(Qt::AlignCenter);
        centerLayout->addWidget(profileNameLabel);

        // Large avatar display - Standing pose
        mainAvatar = new MinecraftAvatarWidget(this);
        mainAvatar->setMinimumSize(500, 500);
        mainAvatar->setBackgroundColor(QColor(60, 60, 60));
        centerLayout->addWidget(mainAvatar);

        mainLayout->addWidget(centerPanel, 3);

        // Right panel: Different views
        QWidget *rightPanel = new QWidget(this);
        QVBoxLayout *rightLayout = new QVBoxLayout(rightPanel);

        QLabel *viewsLabel = new QLabel("Different Poses", this);
        viewsLabel->setStyleSheet("font-size: 14px; font-weight: bold;");
        rightLayout->addWidget(viewsLabel);

        // Small avatar 1 - Waving pose
        QLabel *wave Label = new QLabel("Waving:", this);
        rightLayout->addWidget(waveLabel);

        wavingAvatar = new MinecraftAvatarWidget(this);
        wavingAvatar->setFixedSize(200, 200);
        wavingAvatar->setBackgroundColor(QColor(70, 70, 70));
        rightLayout->addWidget(wavingAvatar);

        // Small avatar 2 - Walking pose
        QLabel *walkLabel = new QLabel("Walking:", this);
        rightLayout->addWidget(walkLabel);

        walkingAvatar = new MinecraftAvatarWidget(this);
        walkingAvatar->setFixedSize(200, 200);
        walkingAvatar->setBackgroundColor(QColor(70, 70, 70));
        rightLayout->addWidget(walkingAvatar);

        // Small avatar 3 - Crouching pose
        QLabel *crouchLabel = new QLabel("Crouching:", this);
        rightLayout->addWidget(crouchLabel);

        crouchingAvatar = new MinecraftAvatarWidget(this);
        crouchingAvatar->setFixedSize(200, 200);
        crouchingAvatar->setBackgroundColor(QColor(70, 70, 70));
        rightLayout->addWidget(crouchingAvatar);

        rightLayout->addStretch();

        mainLayout->addWidget(rightPanel, 1);
    }

    void loadProfiles()
    {
        // In a real launcher, you'd load from settings/config files
        // For this example, we'll create some sample profiles

        Profile profile1;
        profile1.id = "player1";
        profile1.name = "Steve";
        profile1.skinPath = "skins/steve.png";  // Your skin files
        profile1.savedPose = "";  // Default pose
        profiles.append(profile1);

        Profile profile2;
        profile2.id = "player2";
        profile2.name = "Alex";
        profile2.skinPath = "skins/alex.png";
        profile2.savedPose = "";
        profiles.append(profile2);

        // Populate list
        for (const Profile &p : profiles) {
            profileList->addItem(p.name);
        }

        // Select first profile
        if (!profiles.isEmpty()) {
            profileList->setCurrentRow(0);
        }
    }

    void onProfileSelected(int index)
    {
        if (index < 0 || index >= profiles.size()) {
            return;
        }

        const Profile &profile = profiles[index];
        profileNameLabel->setText(profile.name);

        // Load the same skin into ALL avatar widgets
        QString skinPath = profile.skinPath;

        // Main avatar - Use saved pose or default
        mainAvatar->loadSkin(skinPath);
        if (!profile.savedPose.isEmpty()) {
            mainAvatar->loadPoseFromJson(profile.savedPose);
        } else {
            mainAvatar->setDefaultPose();
        }
        mainAvatar->setCameraDistance(6.0f);

        // Waving avatar - Same skin, different pose
        wavingAvatar->loadSkin(skinPath);
        wavingAvatar->setWavingPose();
        wavingAvatar->setCameraDistance(5.0f);

        // Walking avatar - Same skin, walking pose
        walkingAvatar->loadSkin(skinPath);
        walkingAvatar->setWalkingPose(0.25f);  // Mid-stride
        walkingAvatar->setCameraDistance(5.0f);

        // Crouching avatar - Same skin, crouching pose
        crouchingAvatar->loadSkin(skinPath);
        crouchingAvatar->setCrouchingPose();
        crouchingAvatar->setCameraDistance(5.0f);
    }

private:
    QListWidget *profileList;
    QLabel *profileNameLabel;

    // Multiple avatar widgets showing the same skin in different poses
    MinecraftAvatarWidget *mainAvatar;
    MinecraftAvatarWidget *wavingAvatar;
    MinecraftAvatarWidget *walkingAvatar;
    MinecraftAvatarWidget *crouchingAvatar;

    QList<Profile> profiles;
};

// Example: Programmatic API usage
void apiUsageExample()
{
    /*
     * This shows how you'd use the widget as an API in your code
     */

    // Create widget
    MinecraftAvatarWidget *avatar = new MinecraftAvatarWidget();

    // Load skin from your profile system
    QString profileSkinPath = "/path/to/profiles/123/skin.png";
    avatar->loadSkin(profileSkinPath);

    // Set a custom pose programmatically
    avatar->setHeadRotation(10, 15, 0);      // Look up and right
    avatar->setBodyRotation(0, 10, 0);       // Slight body turn
    avatar->setRightArmRotation(-90, 0, 20); // Right arm raised (waving)
    avatar->setLeftArmRotation(0, 0, 0);     // Left arm at side
    avatar->setCameraDistance(5.5f);

    // Save this pose for the profile
    QString poseJson = avatar->poseToJson();
    // Store poseJson in your profile settings

    // Later, when loading the profile again:
    avatar->loadPoseFromJson(poseJson);

    // Or use a preset
    avatar->setDefaultPose();
    avatar->setWalkingPose(0.5f);
}

// Example: Multiple instances for different screens
class MultiScreenExample
{
public:
    void showProfileInDifferentPlaces(const QString &skinPath)
    {
        // Profile selection screen - 64x64 icon with default pose
        MinecraftAvatarWidget *icon = new MinecraftAvatarWidget();
        icon->setFixedSize(64, 64);
        icon->loadSkin(skinPath);
        icon->setDefaultPose();
        icon->setCameraDistance(6.0f);
        // Add to selection UI

        // Main menu - Large display with waving
        MinecraftAvatarWidget *menuAvatar = new MinecraftAvatarWidget();
        menuAvatar->setMinimumSize(300, 400);
        menuAvatar->loadSkin(skinPath);
        menuAvatar->setWavingPose();
        menuAvatar->setCameraDistance(7.0f);
        // Add to main menu

        // Loading screen - Animated running
        MinecraftAvatarWidget *loadingAvatar = new MinecraftAvatarWidget();
        loadingAvatar->setFixedSize(200, 200);
        loadingAvatar->loadSkin(skinPath);

        // Animate with a timer
        QTimer *animTimer = new QTimer();
        float phase = 0.0f;
        QObject::connect(animTimer, &QTimer::timeout, [loadingAvatar, &phase]() {
            phase += 0.05f;
            if (phase > 1.0f) phase = 0.0f;
            loadingAvatar->setRunningPose(phase);
        });
        animTimer->start(50);
        // Add to loading screen
    }
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    MinecraftLauncher launcher;
    launcher.show();

    return app.exec();
}

#include "launcher_integration_example.moc"
