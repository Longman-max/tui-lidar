#!/usr/bin/env python3
import socket
import struct
import time
import os
import sys

UDP_IP = "127.0.0.1"
UDP_PORT = 8080
BATCH_SIZE = 1000

def read_pcd(filepath):
    points = []
    with open(filepath, 'r') as f:
        data_section = False
        for line in f:
            line = line.strip()
            if not line or line.startswith('#'):
                continue
            if not data_section:
                # Wait until we see the DATA ascii header
                if line.startswith('DATA'):
                    data_section = True
                continue
            
            # Inside the data section, extract the X, Y, Z coordinates
            parts = line.split()
            if len(parts) >= 3:
                try:
                    x, y, z = float(parts[0]), float(parts[1]), float(parts[2])
                    points.append((x, y, z))
                except ValueError:
                    pass
    return points

def main():
    # Automatically fallback to sample.pcd if terrain.pcd doesn't exist
    filepath = "data/terrain.pcd"
    if not os.path.exists(filepath):
        filepath = "data/sample.pcd"
        if not os.path.exists(filepath):
            print(f"Error: Neither data/terrain.pcd nor data/sample.pcd was found.")
            sys.exit(1)
            
    print(f"Loading data from {filepath}...")
    points = read_pcd(filepath)
    print(f"Loaded {len(points)} points.")
    
    if not points:
        print("No points to broadcast.")
        sys.exit(0)

    # Initialize UDP socket targeting localhost
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    
    print(f"Starting simulated LiDAR UDP broadcast to {UDP_IP}:{UDP_PORT}...")
    print("Press Ctrl+C to stop.")
    
    try:
        while True:
            # Chunk the points array into batch sizes to fit within MTU UDP limits
            for i in range(0, len(points), BATCH_SIZE):
                batch = points[i:i + BATCH_SIZE]
                
                # Format string: little-endian (<), 3 floats ('fff') per point
                format_str = f"<{len(batch) * 3}f"
                
                # Flatten the list of tuples into a flat 1D array of floats
                flat_coords = []
                for pt in batch:
                    flat_coords.extend(pt)
                    
                # Pack the raw float array directly into a binary byte string
                packet = struct.pack(format_str, *flat_coords)
                sock.sendto(packet, (UDP_IP, UDP_PORT))
                
                # Add a simulated 10ms hardware rotation delay between chunks
                time.sleep(0.01) 
    except KeyboardInterrupt:
        print("\nHardware broadcaster stopped safely.")

if __name__ == "__main__":
    main()
