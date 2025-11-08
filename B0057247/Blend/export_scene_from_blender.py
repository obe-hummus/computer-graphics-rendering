""" 
This script EXPORTS a json file of scene objects from blender.
"""

import bpy
import json
import os
import shutil

def camera_data(obj):
    if obj.type != 'CAMERA':
        return None

    return {
        "type": "CAMERA",
        "name": obj.name,
        "translation": list(obj.location),
        "rotation_euler": list(obj.rotation_euler),
        "sensor_width": obj.data.sensor_width,
        "sensor_height": obj.data.sensor_height,
        "focal_length": obj.data.lens,
        "resolution_x": bpy.context.scene.render.resolution_x,
        "resolution_y": bpy.context.scene.render.resolution_y,
        # additional fields 
        "sensor_fit": obj.data.sensor_fit,
        "fov_x_rad": obj.data.angle_x,
        "fov_y_rad": obj.data.angle_y,
        "shift_x": obj.data.shift_x,
        "shift_y": obj.data.shift_y,
        "clip_start": obj.data.clip_start,
        "clip_end": obj.data.clip_end,
        # Full camera world transform 
        "matrix_world": [list(row) for row in obj.matrix_world]
    }

def point_light_data(obj):
    light = obj.data
    if light.type != 'POINT':
        return None
    return {
        "type": "POINT_LIGHT",
        "name": obj.name,
        "location": list(obj.location),
        "radiant_intensity": light.energy  # Blender energy ≈ radiant intensity
    }

def sphere_data(obj):
    # In Blender, primitive spheres are MESH objects scaled from a unit sphere.
    if obj.type != 'MESH' or "Sphere" not in obj.name:
        return None
    return {
        "type": "SPHERE",
        "name": obj.name,
        "translation": list(obj.location),
        "rotation_euler": list(obj.rotation_euler),
        "scale": list(obj.scale)
    }

def cube_data(obj):
    if obj.type != 'MESH' or "Cube" not in obj.name:
        return None
    return {
        "type": "CUBE",
        "name": obj.name,
        "translation": list(obj.location),
        "rotation_euler": list(obj.rotation_euler),
        "scale": list(obj.scale)
    }

def cylinder_data(obj):
    if obj.type != 'MESH' or "Cylinder" not in obj.name:
        return None
    return {
        "type": "CYLINDER",
        "name": obj.name,
        "translation": list(obj.location),
        "rotation_euler": list(obj.rotation_euler),
        "scale": list(obj.scale)
    }

def plane_data(obj):
    if obj.type != 'MESH' or "Plane" not in obj.name:
        return None
    return {
        "type": "PLANE",
        "name": obj.name,
        "translation": list(obj.location),
        "rotation_euler": list(obj.rotation_euler),
        "scale": list(obj.scale)
    }

def material_data(mat, export_dir):
    """extract key principled BSDF parameters and export texture if present"""
    if not mat:
        return None
    mat_info = {
        "name": mat.name,
        "base_color": [1.0, 1.0, 1.0],
        "specular": 0.5,
        "roughness": 0.5,
        "metallic": 0.0,
        "ior": 1.45,
        "alpha": 1.0,
        "texture": None
    }

    if not mat.use_nodes or not mat.node_tree:
        return mat_info
    
    for node in mat.node_tree.nodes:
        # principled BSDF
        if node.type == 'BSDF_PRINCIPLED':
            inputs = node.inputs

            base_col = inputs.get("Base Color")
            if base_col and len(base_col.default_value) >= 3:
                mat_info["base_color"] = list(base_col.default_value[:3])

            specular = inputs.get("Specular")
            if specular:
                mat_info["specular"] = float(specular.default_value)

            roughness = inputs.get("Roughness")
            if roughness:
                mat_info["roughness"] = float(roughness.default_value)

            metallic = inputs.get("Metallic")
            if metallic:
                mat_info["metallic"] = float(metallic.default_value)

            ior = inputs.get("IOR")
            if ior:
                mat_info["ior"] = float(ior.default_value)

            alpha = inputs.get("Alpha")
            if alpha:
                mat_info["alpha"] = float(alpha.default_value)
        elif node.type == 'TEX_IMAGE' and node.image:
          img = node.image
          src_path = bpy.path.abspath(img.filepath)
          if os.path.isfile(src_path):
              filename = os.path.basename(src_path)
              dst_path = os.path.join(export_dir, filename)

              # Copy image to export dir if not already there
              if src_path != dst_path:
                  try:
                      shutil.copy2(src_path, dst_path)
                      print(f"🖼️ Exported texture: {filename}")
                  except Exception as e:
                      print(f"⚠️ Could not export texture {src_path}: {e}")

              mat_info["texture"] = filename
    
    return mat_info

def export_scene_to_json(filepath):
    scene = bpy.context.scene
    objects_data = []

    for obj in scene.objects:
        if obj.type == 'CAMERA':
            objects_data.append(camera_data(obj))
        elif obj.type == 'LIGHT' and obj.data.type == 'POINT':
            objects_data.append(point_light_data(obj))
        elif obj.type == 'MESH':
            if "Sphere" in obj.name:
                data = sphere_data(obj)
                if data: objects_data.append(data)
            elif "Cube" in obj.name:
                data = cube_data(obj)
                if data: objects_data.append(data)
            elif "Cylinder" in obj.name:
                data = cylinder_data(obj)
                if data: objects_data.append(data)
            elif "Plane" in obj.name:
                data = plane_data(obj)
                if data: objects_data.append(data)

    with open(filepath, 'w', encoding='utf-8') as f:
        json.dump(objects_data, f, indent=4)
    print(f"✅ Scene data written to {filepath}")

# ---- main execution ----
if __name__ == "__main__":
    if bpy.data.filepath:
        base_dir = os.path.dirname(bpy.data.filepath)
    else:
        base_dir = bpy.app.tempdir

    output_path = os.path.join(base_dir, "scene_export_from_blender.json")
    export_scene_to_json(output_path)