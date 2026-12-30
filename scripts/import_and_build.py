"""Headless UE5 Editor Python script: imports Map + Characters + Lobby assets, builds ArenaMap.umap with lighting + NavMesh + PlayerStart."""

import os
import unreal

PROJECT_DIR = unreal.Paths.project_dir()
ASSETS_DIR = os.path.join(PROJECT_DIR, "Assets")


def import_folder(subfolder: str, dest_game_path: str) -> list:
    src_dir = os.path.join(ASSETS_DIR, subfolder)
    if not os.path.isdir(src_dir):
        unreal.log_warning(f"Missing folder: {src_dir}")
        return []
    files = [
        os.path.join(src_dir, f)
        for f in sorted(os.listdir(src_dir))
        if f.lower().endswith((".glb", ".gltf", ".fbx", ".obj"))
    ]
    if not files:
        unreal.log_warning(f"No 3D assets found in: {src_dir}")
        return []

    tasks = []
    for fp in files:
        t = unreal.AssetImportTask()
        t.filename = fp
        t.destination_path = dest_game_path
        t.automated = True
        t.save = True
        t.replace_existing = True
        tasks.append(t)

    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks(tasks)
    imported = []
    for t in tasks:
        imported.extend(t.imported_object_paths or [])
    unreal.log(f"Imported {len(imported)} assets into {dest_game_path}")
    return imported


def build_arena_map() -> None:
    level_sub = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
    map_path = "/Game/Maps/ArenaMap"
    level_sub.new_level(map_path)

    # Lighting & sky atmosphere
    actor_sub = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
    sun = actor_sub.spawn_actor_from_class(unreal.DirectionalLight, unreal.Vector(0, 0, 500), unreal.Rotator(-40, 35, 0))
    if sun:
        sun.set_actor_label("SunLight")
    actor_sub.spawn_actor_from_class(unreal.SkyAtmosphere, unreal.Vector(0, 0, 0))
    actor_sub.spawn_actor_from_class(unreal.SkyLight, unreal.Vector(0, 0, 300))
    actor_sub.spawn_actor_from_class(unreal.ExponentialHeightFog, unreal.Vector(0, 0, 0))

    # PlayerStart
    actor_sub.spawn_actor_from_class(unreal.PlayerStart, unreal.Vector(0, 0, 180))

    # NavMeshBoundsVolume for Enemy AI pathfinding
    nav = actor_sub.spawn_actor_from_class(unreal.NavMeshBoundsVolume, unreal.Vector(0, 0, 0))
    if nav:
        nav.set_actor_scale3d(unreal.Vector(200.0, 200.0, 40.0))

    # Place imported Map meshes or fallback arena floor
    map_assets = unreal.EditorAssetLibrary.list_assets("/Game/Imported/Map", recursive=True)
    placed_map = False
    for asset_path in map_assets:
        obj = unreal.EditorAssetLibrary.load_asset(asset_path)
        if isinstance(obj, unreal.StaticMesh):
            actor = actor_sub.spawn_actor_from_object(obj, unreal.Vector(0, 0, 0))
            if actor:
                placed_map = True

    if not placed_map:
        cube = unreal.EditorAssetLibrary.load_asset("/Engine/BasicShapes/Cube")
        if cube:
            floor = actor_sub.spawn_actor_from_object(cube, unreal.Vector(0, 0, -50))
            if floor:
                floor.set_actor_scale3d(unreal.Vector(80.0, 80.0, 1.0))
                floor.set_actor_label("FallbackArenaFloor")

    level_sub.save_current_level()
    unreal.EditorAssetLibrary.save_directory("/Game", only_if_is_dirty=True, recursive=True)
    unreal.log("Saved /Game/Maps/ArenaMap successfully.")


def main() -> None:
    import_folder("Map", "/Game/Imported/Map")
    import_folder("Characters", "/Game/Imported/Characters")
    import_folder("Lobby", "/Game/Imported/Lobby")
    build_arena_map()


if __name__ == "__main__":
    main()
