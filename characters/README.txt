# RailRush – 5 Original Runner Characters (OBJ)

Five original, low-poly, unrigged humanoid runner character meshes for the RailRush Unreal Engine project.

## Files
- 01_Ayaan_StreetRunner.obj
- 02_Maya_SpeedSkater.obj
- 03_Zayn_TrackPro.obj
- 04_Nova_CityExplorer.obj
- 05_Rio_NightSprinter.obj
- RailRush_CharacterMaterials.mtl

## Import into Unreal Engine
1. Extract the ZIP.
2. In Unreal Editor, open the Content Drawer.
3. Click Import and select an OBJ file.
4. Enable material import if desired; keep the shared MTL file beside the OBJ.
5. Import as a Static Mesh.
6. Create a Blueprint or place the mesh in the level to preview it.

## Model notes
- Approximate height: 1.9 Unreal meters (OBJ units are meters; Unreal import conversion may need scale adjustment).
- Front direction: +X.
- Up direction: +Z.
- Each character is a collection of low-poly mesh components combined into one OBJ file, with named mesh objects and material assignments.
- These are static, unrigged models. They do not include skeletons, skin weights, facial rigs, animations, textures, or LODs.
- The models are intended as original blockout / prototype characters. For production, retopologize or refine, create a humanoid skeleton, skin weights, animation set, and optimized mobile materials.

## Suggested next steps
- Rig all five to one shared Unreal-compatible humanoid skeleton.
- Create run, jump, slide, hit and idle animations.
- Add LODs and mobile texture atlases.
- Verify scale and forward axis on import; Unreal may apply axis conversion depending on import settings.
