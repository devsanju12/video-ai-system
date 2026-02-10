from PIL import Image, ImageDraw, ImageFont
import os

class ImageGenerator:
    def __init__(self, output_dir="assets/images", resolution=(1920, 1080)):
        self.output_dir = output_dir
        self.resolution = resolution
        os.makedirs(self.output_dir, exist_ok=True)

    def generate_dummy_image(self, scene_id):
        image_filename = f"scene_{scene_id}.png"
        image_path = os.path.join(self.output_dir, image_filename)
        
        print(f"Generating dummy image for scene {scene_id}...")
        try:
            img = Image.new('RGB', self.resolution, color = (73, 109, 137))
            d = ImageDraw.Draw(img)
            
            # Try to load a default font, otherwise use a generic one
            try:
                # This path might vary on different systems
                font = ImageFont.truetype("arial.ttf", 80) 
            except IOError:
                font = ImageFont.load_default()
            
            text = f"Scene {scene_id}"
            bbox = d.textbbox((0, 0), text, font=font)
            text_width = bbox[2] - bbox[0]
            text_height = bbox[3] - bbox[1]
            
            # Center the text
            x = (self.resolution[0] - text_width) / 2
            y = (self.resolution[1] - text_height) / 2
            
            d.text((x, y), text, fill=(255,255,255), font=font)
            
            img.save(image_path)
            print(f"Dummy image saved to {image_path}")
            return image_path
        except Exception as e:
            print(f"Error generating dummy image for scene {scene_id}: {e}")
            return None
