import math
import random
import os

def generate_terrain(filepath):
    grid_size = 800
    actual_points = grid_size * grid_size
    
    os.makedirs(os.path.dirname(filepath), exist_ok=True)
    
    with open(filepath, 'w') as f:
        # Standard ASCII .PCD header
        f.write("# .PCD v0.7 - Point Cloud Data file format\n")
        f.write("VERSION 0.7\n")
        f.write("FIELDS x y z\n")
        f.write("SIZE 4 4 4\n")
        f.write("TYPE F F F\n")
        f.write("COUNT 1 1 1\n")
        f.write(f"WIDTH {actual_points}\n")
        f.write("HEIGHT 1\n")
        f.write("VIEWPOINT 0 0 0 1 0 0 0\n")
        f.write(f"POINTS {actual_points}\n")
        f.write("DATA ascii\n")
        
        for i in range(grid_size):
            for j in range(grid_size):
                # Map X and Y coordinates to roughly -40 to 40 meters
                x = (i / float(grid_size - 1)) * 80.0 - 40.0
                y = (j / float(grid_size - 1)) * 80.0 - 40.0
                
                # Fractal Noise (3 Octaves)
                # Octave 1 (Macro): Large sweeping hills
                z_macro = math.sin(x * 0.1) * math.cos(y * 0.08) * 8.0
                
                # Octave 2 (Mid): Jagged ridges and terrain variations
                z_mid = math.sin(x * 0.4) * math.cos(y * 0.4) * 2.5
                
                # Octave 3 (Micro): High-frequency surface roughness
                z_micro = math.sin(x * 1.5) * math.cos(y * 1.5) * 0.4
                
                z = z_macro + z_mid + z_micro
                
                # The Crater
                dx = x - (-10.0)
                dy = y - 5.0
                dist = math.sqrt(dx*dx + dy*dy)
                crater_radius = 18.0
                
                # Raised rim using math.exp
                rim_width = 4.0
                rim_height = 6.0
                rim = rim_height * math.exp(-((dist - crater_radius)**2) / (rim_width**2))
                
                # Deep excavated bowl inside the rim
                bowl_depth = 15.0
                if dist < crater_radius:
                    # Scale based on distance to center to make it deepest in the middle
                    bowl = bowl_depth * (1.0 - (dist / crater_radius)**2)
                else:
                    bowl = 0.0
                
                z += rim - bowl
                
                # Hardware Noise: uniform random jitter
                z += random.uniform(-0.03, 0.03)
                
                f.write(f"{x:.4f} {y:.4f} {z:.4f}\n")

if __name__ == "__main__":
    filepath = "data/terrain.pcd"
    print(f"Generating high-fidelity archaeological terrain to {filepath}...")
    generate_terrain(filepath)
    print("Generation complete! 640,000 points created.")
