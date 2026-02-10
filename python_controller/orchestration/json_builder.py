from typing import Dict, Any, Tuple

class JSONBuilder:
    """
    A helper class to programmatically construct the scene.json object.
    This promotes a clean and readable interface for building the project configuration.
    """
    def __init__(self, project_name: str, output_path: str, temp_video_path: str):
        self.config: Dict[str, Any] = {
            "project_name": project_name,
            "output_path": output_path,
            "temp_video_path": temp_video_path,
            "video_settings": {
                "width": 1920,
                "height": 1080,
                "fps": 30,
                "codec": "avc1"
            },
            "scenes": []
        }

    def add_scene(self, scene_id: int, duration: float, image_path: str, audio_path: str) -> 'JSONBuilder':
        """Adds a new scene with default effects and transitions."""
        scene = {
            "scene_id": scene_id,
            "duration_seconds": duration,
            "image_path": image_path,
            "audio_path": audio_path,
            "effects": {}, # Default: no effects
            "transition": { "type": "none", "duration_seconds": 0.0 } # Default: no transition
        }
        self.config["scenes"].append(scene)
        return self

    def _find_scene(self, scene_id: int) -> Dict[str, Any]:
        """Finds a scene by its ID, raising an error if not found."""
        for scene in self.config["scenes"]:
            if scene["scene_id"] == scene_id:
                return scene
        raise ValueError(f"Scene with ID {scene_id} not found.")

    def with_ken_burns(self, scene_id: int, zoom_start: float, zoom_end: float, 
                       pan_start: Tuple[float, float], pan_end: Tuple[float, float]) -> 'JSONBuilder':
        """Adds or updates the Ken Burns effect for a specific scene."""
        scene = self._find_scene(scene_id)
        scene["effects"]["ken_burns"] = {
            "zoom_start": zoom_start,
            "zoom_end": zoom_end,
            "pan_start_x": pan_start[0],
            "pan_start_y": pan_start[1],
            "pan_end_x": pan_end[0],
            "pan_end_y": pan_end[1]
        }
        return self

    def with_transition(self, scene_id: int, type: str, duration: float) -> 'JSONBuilder':
        """Adds or updates the transition for a specific scene."""
        scene = self._find_scene(scene_id)
        scene["transition"] = {
            "type": type,
            "duration_seconds": duration
        }
        return self
    
    def set_video_settings(self, width: int, height: int, fps: int, codec: str) -> 'JSONBuilder':
        """Updates the global video settings."""
        self.config["video_settings"] = {
            "width": width,
            "height": height,
            "fps": fps,
            "codec": codec
        }
        return self

    def build(self) -> Dict[str, Any]:
        """Returns the final configuration dictionary."""
        return self.config