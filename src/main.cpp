#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <algorithm>
#include <csignal>
#include <atomic>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <rerun.hpp>

// Colormap mapping Z bounding box relative heights to a terrain-like RGB array
rerun::Color colormap(float t) {
    // Clamp t between 0.0 and 1.0
    t = std::max(0.0f, std::min(t, 1.0f));
    
    uint8_t r = 0, g = 0, b = 0;
    if (t < 0.5f) {
        // Deep Blue to Green gradient mapping for lower 50%
        float local_t = t * 2.0f;
        r = 0;
        g = static_cast<uint8_t>(255 * local_t);
        b = static_cast<uint8_t>(255 * (1.0f - local_t));
    } else {
        // Green to Red/Yellow gradient mapping for top 50%
        float local_t = (t - 0.5f) * 2.0f;
        r = static_cast<uint8_t>(255 * local_t);
        g = static_cast<uint8_t>(255 * (1.0f - local_t));
        b = 0;
    }
    return rerun::Color(r, g, b);
}

std::atomic<bool> keep_running(true);

void sigint_handler(int) {
    keep_running = false;
}

int main() {
    std::signal(SIGINT, sigint_handler);

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        std::cerr << "Error opening socket" << std::endl;
        return 1;
    }

    // Set close-on-exec so the spawned Rerun viewer doesn't inherit the UDP socket
    fcntl(sockfd, F_SETFD, FD_CLOEXEC);

    int flags = fcntl(sockfd, F_GETFL, 0);
    if (flags == -1) flags = 0;
    fcntl(sockfd, F_SETFL, flags | O_NONBLOCK);

    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        std::cerr << "Error binding socket to port 8080" << std::endl;
        close(sockfd);
        return 1;
    }

    const auto rec = rerun::RecordingStream("lidar_point_cloud");
    rec.spawn().exit_on_failure();

    const size_t FRAME_SIZE = 640000;
    std::vector<rerun::Position3D> positions;
    std::vector<rerun::Color> colors;
    std::vector<float> z_values;
    
    positions.reserve(FRAME_SIZE);
    colors.reserve(FRAME_SIZE);
    z_values.reserve(FRAME_SIZE);

    char buffer[65536];

    std::cout << "Listening for UDP packets on port 8080..." << std::endl;

    while (keep_running) {
        struct sockaddr_in cli_addr;
        socklen_t clilen = sizeof(cli_addr);
        
        ssize_t n = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&cli_addr, &clilen);
        
        if (n > 0) {
            size_t num_floats = n / sizeof(float);
            float* data = reinterpret_cast<float*>(buffer);
            
            for (size_t i = 0; i + 2 < num_floats; i += 3) {
                float x = data[i];
                float y = data[i+1];
                float z = data[i+2];
                positions.push_back({x, y, z});
                z_values.push_back(z);
            }
            
            if (positions.size() >= FRAME_SIZE) {
                float minZ = std::numeric_limits<float>::max();
                float maxZ = -std::numeric_limits<float>::max();

                for (float z : z_values) {
                    if (z < minZ) minZ = z;
                    if (z > maxZ) maxZ = z;
                }

                float rangeZ = maxZ - minZ;
                if (rangeZ <= 0.0f) rangeZ = 1.0f;
                
                for (float z : z_values) {
                    float relativeZ = (z - minZ) / rangeZ;
                    colors.push_back(colormap(relativeZ));
                }

                rec.log("world/live_lidar", rerun::Points3D(positions).with_colors(colors));

                positions.clear();
                colors.clear();
                z_values.clear();
            }
        } else {
            usleep(1000); // 1ms sleep
        }
    }

    close(sockfd);
    std::cout << "Socket closed. Exiting." << std::endl;
    return 0;
}
