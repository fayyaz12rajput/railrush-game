# RailRush - Blender 3.6 / 4.x rigging + animation + FBX export
# Run from Blender: Scripting > Open > Run Script.
# Imports the five supplied OBJ characters, builds a consistent humanoid armature,
# binds mesh with automatic weights, creates basic prototype actions, and exports FBX.
#
# IMPORTANT:
# This is an automated prototype rig. Automatic weights must be inspected in Blender.
# Separate primitive-like body pieces may need topology/joint cleanup and weight painting
# for production-quality deformation. The script does NOT claim to replace that QA.

import bpy, os, math
from mathutils import Vector

ROOT = os.path.dirname(bpy.data.filepath) if bpy.data.filepath else bpy.path.abspath("//")
# If the script is run from Blender's Text Editor without a saved .blend, set this path:
INPUT_ZIP_EXTRACTED_FOLDER = os.path.join(ROOT, "RailRush_5_Characters")
OUTPUT_FOLDER = os.path.join(ROOT, "RailRush_Rigged_FBX")
CHARACTERS = [
    "01_Ayaan_StreetRunner",
    "02_Maya_SpeedSkater",
    "03_Zayn_TrackPro",
    "04_Nova_CityExplorer",
    "05_Rio_NightSprinter",
]

def clear_scene():
    bpy.ops.object.select_all(action='SELECT')
    bpy.ops.object.delete(use_global=False)
    for datablocks in (bpy.data.meshes, bpy.data.armatures, bpy.data.actions):
        # Keep datablocks safe; Blender will purge unused on save.
        pass

def import_obj(path):
    if hasattr(bpy.ops.wm, "obj_import"):
        bpy.ops.wm.obj_import(filepath=path)
    else:
        bpy.ops.import_scene.obj(filepath=path)

def create_armature(name):
    arm_data = bpy.data.armatures.new(name + "_Skeleton")
    arm = bpy.data.objects.new(name + "_Rig", arm_data)
    bpy.context.collection.objects.link(arm)
    bpy.context.view_layer.objects.active = arm
    arm.select_set(True)
    bpy.ops.object.mode_set(mode='EDIT')

    # Model coordinates: X = character width, Y = depth, Z = up.
    bones = {}
    def bone(n, head, tail, parent=None, connected=False):
        b = arm_data.edit_bones.new(n)
        b.head = head
        b.tail = tail
        if parent:
            b.parent = bones[parent]
            b.use_connect = connected
        bones[n] = b

    bone("root", (0,0,0.02), (0,0,0.20))
    bone("pelvis", (0,0,0.88), (0,0,1.02), "root")
    bone("spine_01", (0,0,1.02), (0,0,1.20), "pelvis", True)
    bone("spine_02", (0,0,1.20), (0,0,1.38), "spine_01", True)
    bone("neck", (0,0,1.38), (0,0,1.55), "spine_02", True)
    bone("head", (0,0,1.55), (0,0,1.82), "neck", True)

    for side, sign in (("L", -1), ("R", 1)):
        bone("clavicle_"+side, (0,0,1.34), (sign*0.19,0,1.34), "spine_02")
        bone("upperarm_"+side, (sign*0.19,0,1.34), (sign*0.34,0,1.18), "clavicle_"+side, True)
        bone("lowerarm_"+side, (sign*0.34,0,1.18), (sign*0.47,0,1.02), "upperarm_"+side, True)
        bone("hand_"+side, (sign*0.47,0,1.02), (sign*0.51,0,0.96), "lowerarm_"+side, True)
        bone("thigh_"+side, (sign*0.11,0,0.90), (sign*0.12,0,0.53), "pelvis")
        bone("calf_"+side, (sign*0.12,0,0.53), (sign*0.12,0,0.16), "thigh_"+side, True)
        bone("foot_"+side, (sign*0.12,0,0.16), (sign*0.12,0.18,0.08), "calf_"+side, True)

    bpy.ops.object.mode_set(mode='OBJECT')
    arm.select_set(False)
    return arm

def create_action(arm, name, pose_keys):
    bpy.context.view_layer.objects.active = arm
    bpy.ops.object.mode_set(mode='POSE')
    for pb in arm.pose.bones:
        pb.rotation_mode = 'XYZ'
    action = bpy.data.actions.new(name)
    arm.animation_data_create()
    arm.animation_data.action = action

    for frame, rotations in pose_keys:
        for bone_name, rot in rotations.items():
            pb = arm.pose.bones.get(bone_name)
            if not pb:
                continue
            pb.rotation_euler = rot
            pb.keyframe_insert(data_path="rotation_euler", frame=frame, group=bone_name)
    bpy.ops.object.mode_set(mode='OBJECT')
    action.frame_range = (min(k[0] for k in pose_keys), max(k[0] for k in pose_keys))
    return action

def make_actions(arm, prefix):
    # Prototype cycles. Animation curves are simple starter motion; polish in Blender/Maya.
    zero = (0.0, 0.0, 0.0)
    run_a = {
        "upperarm_L": (0.65,0,0.18), "upperarm_R": (-0.65,0,-0.18),
        "lowerarm_L": (-0.25,0,0), "lowerarm_R": (-0.25,0,0),
        "thigh_L": (-0.65,0,0), "thigh_R": (0.65,0,0),
        "calf_L": (0.35,0,0), "calf_R": (0.10,0,0),
        "spine_01": (0.08,0,0)
    }
    run_b = {
        "upperarm_L": (-0.65,0,-0.18), "upperarm_R": (0.65,0,0.18),
        "lowerarm_L": (-0.25,0,0), "lowerarm_R": (-0.25,0,0),
        "thigh_L": (0.65,0,0), "thigh_R": (-0.65,0,0),
        "calf_L": (0.10,0,0), "calf_R": (0.35,0,0),
        "spine_01": (0.08,0,0)
    }
    idle = {"upperarm_L": (0.04,0,0.08), "upperarm_R": (0.04,0,-0.08)}
    jump = {"thigh_L": (-0.85,0,0), "thigh_R": (-0.85,0,0),
            "calf_L": (0.65,0,0), "calf_R": (0.65,0,0),
            "upperarm_L": (1.1,0,0), "upperarm_R": (1.1,0,0)}
    slide = {"spine_01": (0.95,0,0), "spine_02": (0.65,0,0),
             "thigh_L": (-0.8,0,0), "thigh_R": (-0.8,0,0),
             "calf_L": (1.15,0,0), "calf_R": (1.15,0,0)}
    return [
        create_action(arm, prefix+"_Idle", [(1,idle),(30,idle)]),
        create_action(arm, prefix+"_Run", [(1,run_a),(9,run_b),(17,run_a)]),
        create_action(arm, prefix+"_Jump", [(1,idle),(6,jump),(18,jump),(25,idle)]),
        create_action(arm, prefix+"_Slide", [(1,idle),(6,slide),(20,slide),(26,idle)]),
    ]

def export_fbx(filepath, arm, meshes, action):
    bpy.ops.object.select_all(action='DESELECT')
    arm.select_set(True)
    for obj in meshes:
        obj.select_set(True)
    bpy.context.view_layer.objects.active = arm
    arm.animation_data.action = action
    bpy.ops.export_scene.fbx(
        filepath=filepath, use_selection=True, object_types={'ARMATURE','MESH'},
        apply_scale_options='FBX_SCALE_ALL', add_leaf_bones=False,
        bake_anim=True, bake_anim_use_all_bones=True, bake_anim_use_nla_strips=False,
        bake_anim_use_all_actions=False, axis_forward='-Y', axis_up='Z',
        mesh_smooth_type='FACE', use_mesh_modifiers=True
    )

os.makedirs(OUTPUT_FOLDER, exist_ok=True)
for char in CHARACTERS:
    clear_scene()
    obj_path = os.path.join(INPUT_ZIP_EXTRACTED_FOLDER, char + ".obj")
    if not os.path.exists(obj_path):
        print("SKIP - missing OBJ:", obj_path)
        continue

    import_obj(obj_path)
    meshes = [o for o in bpy.context.scene.objects if o.type == 'MESH']
    if not meshes:
        print("SKIP - no mesh objects:", char)
        continue

    # Join separate OBJ parts into one skinned mesh while preserving material slots.
    bpy.ops.object.select_all(action='DESELECT')
    for o in meshes:
        o.select_set(True)
    bpy.context.view_layer.objects.active = meshes[0]
    bpy.ops.object.join()
    body = bpy.context.object
    body.name = char + "_Body"

    # Apply object transforms before binding.
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    arm = create_armature(char)

    # Automatic heat weights; if it fails, leave the mesh unparented and report clearly.
    bpy.ops.object.select_all(action='DESELECT')
    body.select_set(True)
    arm.select_set(True)
    bpy.context.view_layer.objects.active = arm
    try:
        bpy.ops.object.parent_set(type='ARMATURE_AUTO')
        bind_ok = True
    except Exception as exc:
        bind_ok = False
        print("AUTO WEIGHT FAILED for", char, ":", exc)
        body.parent = arm
        print("Fallback is rigid object parenting only; manually weight paint before production.")

    actions = make_actions(arm, char)
    # Save a .blend scene containing rig + actions.
    bpy.ops.object.select_all(action='DESELECT')
    body.select_set(True); arm.select_set(True)
    bpy.context.view_layer.objects.active = arm
    bpy.ops.wm.save_as_mainfile(filepath=os.path.join(OUTPUT_FOLDER, char + "_Rigged.blend"))

    # Export each action separately so Unreal can import each animation clip.
    for action in actions:
        fbx_path = os.path.join(OUTPUT_FOLDER, char + "_" + action.name.split("_")[-1] + ".fbx")
        export_fbx(fbx_path, arm, [body], action)

    print("DONE:", char, "| auto weights:", bind_ok)

print("RailRush rigging pipeline finished. Inspect every rig and animation before game use.")
