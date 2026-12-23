# Break Out

A top-down stealth escape game made in C++ during my second trimester at DigiPen
(team project, 2025).

You can only see what's right around you. Sneak past guards and security cameras,
hide in boxes and chests, crawl through vents and use items to unlock the exit
before time runs out.

![Gameplay](gameplay.png)

*Debug view showing a full level, with guard and camera vision cones:*

![Debug view of a full level](debug-map.png)

## My part
I mostly worked on the items and abilities system.
- Hiding in boxes and chests, including blocking movement while inside
- Vents, plus the screwdriver needed to open them
- The towel item that disables security cameras
- Placing items and vents across all 3 levels
- Fixing item bugs between levels, collision and the timer

## Built with
C++, AlphaEngine, Visual Studio

## How to run
This needs DigiPen's AlphaEngine, which isn't included since it belongs to DigiPen.
With AlphaEngine in `Extern/AlphaEngine`, open `CSD1451-SEP.sln` in Visual Studio,
set it to **Release / x64** and press **Ctrl + F5**.
