RAILRUSH ORIGINAL 3D ASSET PACK
================================

This pack contains 27 original procedural low-poly OBJ assets designed
for a 3-lane endless runner prototype. These are newly generated meshes, not
extracted from Subway Surfers or another commercial game.

CONTENTS
- Train_Engine, Train_Carriage
- Rail_Track_Segment, Station_Platform, Rail_Signal, Crossing_Barrier
- Wooden_Crate, Oil_Barrel, Traffic_Cone, Low_Overhead_Beam, Jump_Ramp
- Station_Bench, Street_Lamp, City_Tree, City_Building, Station_Kiosk
- Tunnel_Portal, Safety_Fence, Station_Road_Sign
- Collectible_Coin, Magnet_Powerup, Jetpack_Powerup, Shield_Powerup,
  Speed_Sneaker_Powerup
- Station_Trash_Bin, Delivery_Van_Obstacle, Service_Cart_Obstacle

FILES
OBJ_Models/ : OBJ meshes and matching MTL material files.
Import_All_Assets_Blender.py : helper to import all OBJ models into Blender collections.

USAGE
1. Extract this ZIP.
2. Open Blender and use File > Import > Wavefront (.obj) to import individual assets.
   Or run Import_All_Assets_Blender.py from Blender's Scripting workspace.
3. Inspect scale, normals, materials, collision shapes and pivots.
4. Export selected assets as FBX for Unreal Engine 5, or import OBJ directly.
5. In Unreal, create collision meshes / simple collision, LODs, material instances,
   Nanite policy (usually unnecessary for these low-poly mobile assets), and optimize.

IMPORTANT
These are original stylized prototype meshes, not finished AAA production assets.
They are static meshes; they do not include skeletal rigs or animations. Train
movement, wheel rotation, coin spin, pickup effects, obstacle logic, spawning,
sound, particles, and gameplay code must be implemented in Unreal Engine.
Use modular track pieces repeatedly to build an endless level. Add your own
signage/branding and polish. Check object orientation and dimensions after import.

Recommended conventions:
- Forward direction: +Y for train and track assets.
- Up direction: +Z.
- Approximate meter scale.
- Keep reusable pivots at sensible origins; reposition pivots in Blender if needed.
