# UE5 Offline Arena Game (Headless C++ + Kaggle/Colab Setup)

Headless Unreal Engine 5.4+ starter project built for **Phone + GitHub + Kaggle T4 / Google Colab**.

## Structure
- `OfflineArena.uproject` — UE5 project descriptor (`Interchange` + `GLTFExporter` enabled)
- `Source/OfflineArena/` — C++ `GameMode`, `Character` (movement + camera + shooting + damage), and `EnemyAIController` (NavMesh patrol + player chase + melee/damage)
- `Config/game_manifest.json` — JSON config for enemy spawn points and counts
- `scripts/import_and_build.py` — Headless `UnrealEditor-Cmd` Python script that imports `Assets/Map/*`, `Assets/Characters/*`, `Assets/Lobby/*` and saves `/Game/Maps/ArenaMap`
- `notebooks/UE5_Kaggle_Setup.ipynb` — Ready-to-run Kaggle / Colab notebook for UE5 SDK caching, Android NDK setup, headless 1080p render check, and packaging

## Where to put your assets
- `Assets/Map/` — Map `.glb` / `.gltf` / `.fbx`
- `Assets/Characters/` — Player & Enemy `.glb` / `.fbx`
- `Assets/Lobby/` — Lobby `.glb` / `.fbx`
