RAILRUSH - 5 CHARACTER RIGGING PACKAGE

WHAT IS INCLUDED
1) Original_5_Character_OBJ.zip - the five original OBJ prototype characters.
2) RailRush_AutoRig_Export.py - Blender automation script that imports each OBJ,
   creates a consistent humanoid armature, attempts automatic skin weights,
   creates prototype Idle/Run/Jump/Slide actions, and exports FBX clips plus .blend files.

IMPORTANT HONEST LIMITATION
I cannot run Blender in this environment, so I cannot truthfully attach prebuilt,
verified rigged FBX files. This package contains the source models and a script
that generates them on your computer inside Blender. The script is an automated
first-pass rig, not final AAA-quality character art. Inspect and correct weights,
joint intersections, foot orientation, and animation poses before shipping.

HOW TO GENERATE
1. Install Blender 3.6 LTS or Blender 4.x.
2. Extract Original_5_Character_OBJ.zip. It creates a folder named
   RailRush_5_Characters containing the five OBJ files and MTL.
3. Extract that folder beside this script, so the structure is:
      YourFolder/
        RailRush_AutoRig_Export.py
        RailRush_5_Characters/
          01_Ayaan_StreetRunner.obj
          ...
4. Open Blender. Go to Scripting > Open and open RailRush_AutoRig_Export.py.
5. If Blender's current .blend has not been saved, set ROOT at the top of the
   script to the folder containing RailRush_5_Characters.
   Example: ROOT = r"D:\RailRush"
6. Press Run Script. Output appears in RailRush_Rigged_FBX.
7. Open each *_Rigged.blend file and test the rig in Pose Mode. Check all
   four actions. If automatic weights fail or distort parts, use Weight Paint
   and correct the weights.
8. Import the FBX files into Unreal Engine. Import the first character with
   Import Mesh + Skeleton. For the same character's animation FBXs, select
   the existing skeleton. Since all five models use the same bone names,
   Unreal may reuse a common skeleton only after confirming matching bone
   hierarchy, proportions, and retarget settings. Do not force compatibility
   if Unreal reports a mismatch.

UE5 NOTES
- Import scale and forward orientation may need adjustment in the FBX import dialog.
- Set the character's root motion policy consistently with your movement code.
- For a production runner, add polished animation transitions, root/foot motion
  cleanup, collision capsules, LODs, materials, and mobile optimization.
- This starter script does not generate facial animation, cloth simulation,
  advanced fingers, bespoke textures, or production-ready locomotion.

CHARACTER LIST
Ayaan StreetRunner
Maya SpeedSkater
Zayn TrackPro
Nova CityExplorer
Rio NightSprinter
