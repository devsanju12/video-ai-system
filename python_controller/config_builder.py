import json

class ConfigBuilder:
    def __init__(self, project_name, fps, resolution, background_music, scenes):
        self.project_name = project_name
        self.fps = fps
        self.resolution = resolution
        self.background_music = background_music
        self.scenes = scenes

    def build_config(self):
        config = {
            "project_name": self.project_name,
            "fps": self.fps,
            "resolution": self.resolution,
            "background_music": self.background_music,
            "scenes": self.scenes
        }
        return config
