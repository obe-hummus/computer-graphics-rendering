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
      
    mat = obj.material_slots[0].material if obj.material_slots else None
    
    return {
        "type": "SPHERE",
        "name": obj.name,
        "translation": list(obj.location),
        "rotation_euler": list(obj.rotation_euler),
        "scale": list(obj.scale),
        "material": material_data(mat)
    }

def cube_data(obj):
    if obj.type != 'MESH' or "Cube" not in obj.name:
        return None
      
    mat = obj.material_slots[0].material if obj.material_slots else None
    
    return {
        "type": "CUBE",
        "name": obj.name,
        "translation": list(obj.location),
        "rotation_euler": list(obj.rotation_euler),
        "scale": list(obj.scale),
        "material": material_data(mat)
    }

def cylinder_data(obj):
    if obj.type != 'MESH' or "Cylinder" not in obj.name:
        return None
      
    mat = obj.material_slots[0].material if obj.material_slots else None
    
    return {
        "type": "CYLINDER",
        "name": obj.name,
        "translation": list(obj.location),
        "rotation_euler": list(obj.rotation_euler),
        "scale": list(obj.scale),
        "material": material_data(mat)
    }

def plane_data(obj):
    if obj.type != 'MESH' or "Plane" not in obj.name:
        return None
      
    mat = obj.material_slots[0].material if obj.material_slots else None
    
    return {
        "type": "PLANE",
        "name": obj.name,
        "translation": list(obj.location),
        "rotation_euler": list(obj.rotation_euler),
        "scale": list(obj.scale),
        "material": material_data(mat)
    }

def material_data(mat):
    """Extract material info from either Principled BSDF or Mix Shader (Diffuse + Glossy)."""
    if not mat:
        return None

    mat_info = {
        "name": mat.name,
        "base_color": [1.0, 1.0, 1.0],
        "specular_color": [1.0, 1.0, 1.0],
        "specular": 0.5,
        "specular_mix": 0.5,
        "roughness": 0.5,
        "metallic": 0.0,
        "ior": 1.45,
        "alpha": 1.0,
        "texture": None,
        "model": "UNKNOWN"
    }

    if not mat.use_nodes or not mat.node_tree:
        print('return with defaults')
        return mat_info

    nodes = mat.node_tree.nodes
    export_dir = os.path.dirname(bpy.data.filepath)

    # --- Detect Principled BSDF ---
    principled = next((n for n in nodes if n.type == 'BSDF_PRINCIPLED'), None)
    if principled:
        inputs = principled.inputs
        mat_info["model"] = "PRINCIPLED"

        base_col = inputs.get("Base Color")
        if base_col and len(base_col.default_value) >= 3:
            mat_info["base_color"] = list(base_col.default_value[:3])

        for key in ["Specular", "Roughness", "Metallic", "IOR", "Alpha"]:
            inp = inputs.get(key)
            if inp:
                mat_info[key.lower()] = float(inp.default_value)

    # --- Detect Mix Shader + Diffuse + Glossy ---
    mix_node = next((n for n in nodes if n.type == 'MIX_SHADER'), None)
    diffuse = next((n for n in nodes if n.type == 'BSDF_DIFFUSE'), None)
    glossy = next((n for n in nodes if n.type == 'BSDF_GLOSSY'), None)

    if mix_node and diffuse and glossy:
        mat_info["model"] = "BLINN_PHONG"

        # Diffuse term
        base_col = diffuse.inputs.get("Color")
        if base_col:
            mat_info["base_color"] = list(base_col.default_value[:3])

        # Glossy term
        spec_col = glossy.inputs.get("Color")
        if spec_col:
            mat_info["specular_color"] = list(spec_col.default_value[:3])

        rough = glossy.inputs.get("Roughness")
        if rough:
            mat_info["roughness"] = float(rough.default_value)

        fac = mix_node.inputs.get("Fac")
        if fac:
            mat_info["specular_mix"] = float(fac.default_value)

    # --- Export texture if any ---
    for node in nodes:
        if node.type == 'TEX_IMAGE' and node.image:
            img = node.image
            src_path = bpy.path.abspath(img.filepath)
            filename_wo_ext = os.path.splitext(os.path.basename(src_path))[0]
            dst_path = os.path.join(export_dir, f"{filename_wo_ext}.ppm")

            try:
                img.save_render(dst_path)
                print(f"🖼️ Exported texture as PPM: {dst_path}")
                mat_info["texture"] = os.path.basename(dst_path)
            except Exception as e:
                print(f"⚠️ Could not export {src_path} as PPM: {e}")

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