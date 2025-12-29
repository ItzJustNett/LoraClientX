# Resources Guide

Place your downloaded assets in the appropriate folders as described below.

## Icons Folder (`resources/icons/`)

Download these 14 SVG icons from https://lucide.dev/:

1. `home.svg` - https://lucide.dev/icons/home
2. `newspaper.svg` - https://lucide.dev/icons/newspaper
3. `settings.svg` - https://lucide.dev/icons/settings
4. `gamepad-2.svg` - https://lucide.dev/icons/gamepad-2
5. `chevron-down.svg` - https://lucide.dev/icons/chevron-down
6. `plus-circle.svg` - https://lucide.dev/icons/plus-circle
7. `play.svg` - https://lucide.dev/icons/play
8. `zap.svg` - https://lucide.dev/icons/zap
9. `shield.svg` - https://lucide.dev/icons/shield
10. `trophy.svg` - https://lucide.dev/icons/trophy
11. `refresh-ccw.svg` - https://lucide.dev/icons/refresh-ccw
12. `monitor.svg` - https://lucide.dev/icons/monitor
13. `volume-2.svg` - https://lucide.dev/icons/volume-2
14. `check.svg` - https://lucide.dev/icons/check

**How to download:** On lucide.dev, click each icon and use "Copy SVG" or click the download button to save as SVG file.

## Images Folder (`resources/images/`)

### Required Images:

1. **background.jpg** - Main background image
   - URL: https://images.unsplash.com/photo-1627856014759-085296122d91?q=80&w=2940&auto=format&fit=crop

2. **custom-ava.png** - Custom avatar shown in center of home view
   - URL: https://xoperr.neocities.org/custom-ava.png

3. **avatar-steve.jpg** - Default user avatar 1
   - URL: https://picsum.photos/seed/steve/100/100

4. **avatar-alex.jpg** - Default user avatar 2
   - URL: https://picsum.photos/seed/alex/100/100

### Optional (for Versions View):

5. **version-1.21.jpg** - Minecraft 1.21 Tricky Trials
6. **version-1.20.jpg** - Minecraft 1.20 Trails & Tales
7. **version-1.19.jpg** - Minecraft 1.19 Wild Update
8. **version-1.18.jpg** - Minecraft 1.18 Caves & Cliffs II
9. **version-1.17.jpg** - Minecraft 1.17 Caves & Cliffs I
10. **version-1.16.jpg** - Minecraft 1.16 Nether Update
11. **version-1.12.jpg** - Minecraft 1.12 World of Color
12. **version-1.8.jpg** - Minecraft 1.8 Bountiful Update

*Note: Version images are optional. The URLs for these are in the constants.tsx file from the web app.*

## Fonts Folder (`resources/fonts/`)

Download the **Inter font** family from Google Fonts:
- URL: https://fonts.google.com/specimen/Inter
- Download all font weights (especially: 400, 500, 600, 700, 900)
- Place the `.ttf` files here

**Recommended files:**
- Inter-Regular.ttf (400)
- Inter-Medium.ttf (500)
- Inter-SemiBold.ttf (600)
- Inter-Bold.ttf (700)
- Inter-Black.ttf (900)

## Quick Download Commands (if you have wget/curl):

```bash
# Background
wget "https://images.unsplash.com/photo-1627856014759-085296122d91?q=80&w=2940&auto=format&fit=crop" -O resources/images/background.jpg

# Custom Avatar
wget "https://xoperr.neocities.org/custom-ava.png" -O resources/images/custom-ava.png

# User Avatars
wget "https://picsum.photos/seed/steve/100/100" -O resources/images/avatar-steve.jpg
wget "https://picsum.photos/seed/alex/100/100" -O resources/images/avatar-alex.jpg
```

## After Adding Resources:

Once you've added all the resources, the C++ application will automatically load them through the Qt Resource System (resources.qrc).
