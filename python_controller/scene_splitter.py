import re

class SceneSplitter:
    def __init__(self, script_content, max_sentences_per_scene=4):
        self.script_content = script_content
        self.max_sentences_per_scene = max_sentences_per_scene

    def split_script(self):
        # Split by blank lines first
        paragraphs = [p.strip() for p in self.script_content.split('\n\n') if p.strip()]
        
        scenes = []
        for paragraph in paragraphs:
            sentences = re.split(r'(?<=[.!?])\s+', paragraph) # Split by sentence-ending punctuation
            
            current_scene_sentences = []
            for sentence in sentences:
                current_scene_sentences.append(sentence)
                if len(current_scene_sentences) >= self.max_sentences_per_scene:
                    scenes.append(" ".join(current_scene_sentences).strip())
                    current_scene_sentences = []
            
            if current_scene_sentences:
                scenes.append(" ".join(current_scene_sentences).strip())
                
        return scenes
