import bpy
import json
import math
import mathutils
from mathutils import Vector, Matrix

# === CONFIG ===
json_path = "scene_export_from_cpp.json"

# === HELPERS ===
def clear_scene():
    bpy.ops.object.select_all(action='SELECT')
    bpy.ops.object.delete(use_global=False)

def look_at(obj, direction: Vector, up=Vector((0, 0, 1))):
    """Rotate object so its -Z axis points along 'direction'."""
    direction = direction.normalized()
    quat = direction.to_track_quat('-Z', 'Y')
    obj.rotation_mode = 'QUATERNION'
    obj.rotation_quaternion = quat

def add_mesh_object(mesh_type, name, location=(0, 0, 0)):
    """Helper for simple mesh creation."""
    if mesh_type == "PLANE":
        bpy.ops.mesh.primitive_plane_add(size=1, location=location)
    elif mesh_type == "CUBE":
        bpy.ops.mesh.primitive_cube_add(size=1, location=location)
    elif mesh_type == "SPHERE":
        bpy.ops.mesh.primitive_uv_sphere_add(radius=1, location=location)
    elif mesh_type == "CYLINDER":
        bpy.ops.mesh.primitive_cylinder_add(radius=1, depth=1, location=location)
    else:
        return None
    obj = bpy.context.active_object
    obj.name = name
    return obj

def create_ray(name, origin, direction, length=5.0, radius=0.02):
    """Create a thin cylinder to represent a ray."""
    dir_vec = Vector(direction).normalized()
    end_point = Vector(origin) + dir_vec * length

    bpy.ops.mesh.primitive_cylinder_add(radius=radius, depth=length, location=(0, 0, 0))
    obj = bpy.context.active_object
    obj.name = name

    # Position and orient the cylinder
    obj.location = (Vector(origin) + end_point) / 2.0  # midpoint
    look_at(obj, dir_vec)
    return obj

# === MAIN ===
with open(json_path, "r") as f:
    scene_data = json.load(f)

clear_scene()

for item in scene_data:
    obj_type = item["type"]
    name = item.get("name", obj_type)

    if obj_type == "POINT_LIGHT":
        light_data = bpy.data.lights.new(name=name, type='POINT')
        light_data.energy = item.get("radiant_intensity", 1000.0)
        light_obj = bpy.data.objects.new(name, light_data)
        bpy.context.collection.objects.link(light_obj)
        light_obj.location = item["location"]

    elif obj_type == "CAMERA":
        cam_data = bpy.data.cameras.new(name)
        cam_obj = bpy.data.objects.new(name, cam_data)
        bpy.context.collection.objects.link(cam_obj)
        cam_obj.location = item["location"]

        # Aim camera using gaze_vector
        gaze = Vector(item["gaze_vector"])
        look_at(cam_obj, gaze)
        cam_data.lens = item.get("focal_length", 50.0)
        cam_data.sensor_width = item.get("sensor_width", 36.0)
        cam_data.sensor_height = item.get("sensor_height", 24.0)

    elif obj_type == "PLANE":
        corners = [Vector(c) for c in item["corner_coordinates"]]
        mesh = bpy.data.meshes.new(name)
        obj = bpy.data.objects.new(name, mesh)
        bpy.context.collection.objects.link(obj)
        mesh.from_pydata(corners, [], [(0, 1, 3, 2)])
        mesh.update()

    elif obj_type == "CUBE":
        obj = add_mesh_object("CUBE", name)
        obj.location = item["translation"]
        obj.rotation_euler = item["rotation_euler"]
        obj.scale = (item["scale"],) * 3

    elif obj_type == "SPHERE":
        obj = add_mesh_object("SPHERE", name, item["location"])
        obj.scale = item["scale"]

    elif obj_type == "CYLINDER":
        obj = add_mesh_object("CYLINDER", name, item["translation"])
        obj.rotation_euler = item["rotation_euler"]
        obj.scale = (item["radius"], item["radius"], item["height"])

    elif obj_type == "RAY":
        create_ray(name, item["origin"], item["direction"], length=5.0)

print("✅ Scene imported successfully.")