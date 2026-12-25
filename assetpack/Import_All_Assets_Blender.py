import bpy, os
BASE = os.path.join(os.path.dirname(bpy.data.filepath), "OBJ_Models")
if not os.path.isdir(BASE):
    BASE = bpy.path.abspath("//OBJ_Models")
for fn in sorted(os.listdir(BASE)):
    if not fn.lower().endswith(".obj"): continue
    name = os.path.splitext(fn)[0]
    col = bpy.data.collections.new(name)
    bpy.context.scene.collection.children.link(col)
    before = set(bpy.context.scene.objects)
    path = os.path.join(BASE, fn)
    if hasattr(bpy.ops.wm, "obj_import"):
        bpy.ops.wm.obj_import(filepath=path)
    else:
        bpy.ops.import_scene.obj(filepath=path)
    new_objs = set(bpy.context.scene.objects) - before
    for ob in new_objs:
        for c in list(ob.users_collection): c.objects.unlink(ob)
        col.objects.link(ob)
print("Imported RailRush modular asset library.")
