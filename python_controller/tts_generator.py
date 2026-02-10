from gtts import gTTS
import os

class TTSGenerator:
    def __init__(self, output_dir="assets/audio"):
        self.output_dir = output_dir
        os.makedirs(self.output_dir, exist_ok=True)

    def generate_tts(self, text, scene_id):
        audio_filename = f"scene_{scene_id}.mp3"
        audio_path = os.path.join(self.output_dir, audio_filename)
        
        print(f"Generating TTS for scene {scene_id}...")
        try:
            tts = gTTS(text=text, lang='en')
            tts.save(audio_path)
            print(f"TTS saved to {audio_path}")
            
            # Placeholder for actual audio duration calculation
            # In a real scenario, you'd use a library like pydub or mutagen
            # to get the exact audio length. For now, we'll estimate based on text length
            # or return a dummy duration.
            
            # Estimate duration based on text length (very rough)
            words_per_minute = 150 # average speaking rate
            word_count = len(text.split())
            estimated_duration_seconds = (word_count / words_per_minute) * 60
            
            # Ensure a minimum duration
            duration = max(3, round(estimated_duration_seconds))
            
            return audio_path, duration
        except Exception as e:
            print(f"Error generating TTS for scene {scene_id}: {e}")
            return None, 0

    # Dummy function to get audio duration (replace with actual library)
    def get_audio_duration(self, audio_path):
        # This is a placeholder. A real implementation would use:
        # from pydub import AudioSegment
        # audio = AudioSegment.from_file(audio_path)
        # return audio.duration_seconds
        
        # For now, return a fixed duration or estimate
        return 5 # seconds
