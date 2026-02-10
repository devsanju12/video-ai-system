import os
import json
import subprocess
from pathlib import Path
from python_controller.scene_splitter import SceneSplitter
from python_controller.script_processor import ScriptProcessor
from python_controller.tts_generator import TTSGenerator
from python_controller.image_generator import ImageGenerator
from python_controller.config_builder import ConfigBuilder

def main():
    script_path = "workspace/script.txt"
    audio_output_dir = "assets/audio"
    image_output_dir = "assets/images"
    scene_config_path = "workspace/scene.json"
    
    # 1. Load script
    with open(script_path, 'r', encoding='utf-8') as f:
        script_content = f.read()

    # 2. Split script into scenes
    scene_splitter = SceneSplitter(script_content)
    scenes_text = scene_splitter.split_script()

    processed_scenes = []
    tts_generator = TTSGenerator(audio_output_dir)
    image_generator = ImageGenerator(image_output_dir)

    for i, scene_text in enumerate(scenes_text):
        scene_id = i + 1
        print(f"Processing scene {scene_id}...")
        
        # 3. Generate TTS
        audio_path, duration = tts_generator.generate_tts(scene_text, scene_id)
        if not audio_path:
            raise RuntimeError(f"TTS generation failed for scene {scene_id}")
        
        # 4. Generate Image (placeholder)
        image_path = image_generator.generate_dummy_image(scene_id)
        if not image_path:
            raise RuntimeError(f"Image generation failed for scene {scene_id}")
        
        processed_scenes.append({
            "id": scene_id,
            "text": scene_text,
            "image": image_path,
            "audio": audio_path,
            "duration": duration,
            "animation": "ken_burns_zoom_in" # Default animation
        })

    # 5. Build scene.json
    background_music_path = "assets/audio/music.mp3"
    if not os.path.exists(background_music_path):
        background_music_path = ""
    config_builder = ConfigBuilder("level_video", 30, "1920x1080", background_music_path, processed_scenes)
    scene_json_content = config_builder.build_config()

    with open(scene_config_path, 'w', encoding='utf-8') as f:
        json.dump(scene_json_content, f, indent=2)

    print(f"Generated scene configuration: {scene_config_path}")

    # 6. Call C++ executable
    cpp_executable = Path("cpp_engine/build/Release/video_renderer_engine.exe").resolve()
    scene_config = Path(scene_config_path).resolve()

    if not cpp_executable.exists():
        raise FileNotFoundError(f"C++ executable not found at {cpp_executable}")

    print("Launching C++ renderer...")
    print("Executable:", cpp_executable)
    print("Scene file:", scene_config)

    result = subprocess.run(
        [str(cpp_executable), str(scene_config)],
        capture_output=True,
        text=True
    )

    print("Return code:", result.returncode)
    print("STDOUT:\n", result.stdout)
    print("STDERR:\n", result.stderr)

    if result.returncode != 0:
        raise RuntimeError("C++ renderer failed")

if __name__ == "__main__":
    main()
