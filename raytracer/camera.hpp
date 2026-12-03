#pragma once

#include <fstream>
#include <iostream>
#include <vector>
#include <omp.h>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "../src/stb_image_write.h"

#include "objects/ob.hpp"
#include "hittable_list.hpp"
#include "header_files.hpp"




using namespace std;    


bool debug_mode = false; // debug view that switches of all techniques and just render using pure ray tracer


colour ray_color(const ray& r, int depth , const hittable& objects) {  //depth specifies how many times the randomized ray bounces happens

    if(!debug_mode){
        if(depth <= 0){
            return colour(0,0,0);  //breaking point
        }
    }


    hit_record rec;

    // object hitting
    if (objects.hit(r, interval(0.0001, infinity), rec)) {
        if(debug_mode){
            
            vec3 C = 0.5*rec.normal +colour(0.5,0.5,0.5);
            return colour(C.x(),C.y(),C.z());
        }
        else{
        vec3 direction = random_unitvector() + rec.normal;   // so we are getting a random vector from the sphere P+n (where P is the point where our original ray hit)
        return 0.1 * ray_color(ray(rec.p, direction),--depth, objects);
        }
    }

    vec3 unit_direction = unit(r.direction());
    auto a = 0.5 * (unit_direction.y() + 1.0);  
    return (1.0 - a) * colour(1.0, 1.0, 1.0) + a * colour(0.5, 0.7, 1.0);
}

class camera {
public: 
    // Image definitions
    double aspect_ratio = 16.0 / 9.0;
    int Im_width = 1600;
    int samples_per_pixel = 100; //antialising samples(number of rays shot)
    vec3 camera_center = point3(0, 0, 0); // Camera position
    double focal_length = 1.0;
    int max_depth = 5;  //diffusing recursive depth (maximum how many time it can run)

    void initialize() {
        Im_height = int(Im_width / aspect_ratio);
        Im_height = (Im_height < 1) ? 1 : Im_height;

        pixel_samples_scale = 1.0 / samples_per_pixel;

        viewport_height = 2.0;
        viewport_width = viewport_height * (double(Im_width) / Im_height);

        auto viewport_u = vec3(viewport_width, 0, 0);
        auto viewport_v = vec3(0, -viewport_height, 0);

        delta_u = viewport_u / Im_width;
        delta_v = viewport_v / Im_height;

        auto viewport_upperleft = camera_center - vec3(0, 0, focal_length) - (viewport_v / 2) - (viewport_u / 2);
        pixel_0_0 = viewport_upperleft + (delta_u + delta_v) / 2;
    }

    ray get_ray(int i, int j) const {
        auto offset = sample_square();
        auto pixel_sample = pixel_0_0
                          + ((i + offset.x()) * delta_u)
                          + ((j + offset.y()) * delta_v);

        auto ray_origin = camera_center;
        auto ray_direction = pixel_sample - ray_origin;

        return ray(ray_origin, ray_direction);
    }

    vec3 sample_square() const {
        return vec3(random_double() - 0.5, random_double() - 0.5, 0);
    }

    void render(const string &path) {
        if(debug_mode){
            samples_per_pixel = 1;
        }
        initialize();

        //world.add(make_shared<sphere>(point3(0, 0, -2), 1));
        world.add(make_shared<triangle>(point3(0.8, -0.5, -1.8),point3(2,-0.5,-1.8),point3(1.4,0.8,-1.8)));
        world.add(make_shared<sphere>(point3(0, -100.5, -1), 100));


        // 1. In-memory buffer so parallel threads don't collide on file I/O
        vector<colour> framebuffer(Im_width * Im_height);

        #pragma omp parallel for schedule(dynamic, 16)
        for (int j = 0; j < Im_height; j++) {
            for (int i = 0; i < Im_width; i++) {
                colour pixel_color(0, 0, 0);
                
                for (int sample = 0; sample < samples_per_pixel; sample++) {
                    ray r = get_ray(i, j);
                    pixel_color += ray_color(r, max_depth,world);
                }
                framebuffer[j * Im_width + i] = pixel_samples_scale * pixel_color;
            }
        }



        vector<uint8_t> byte_buffer(Im_width * Im_height * 3);
        static const interval intensity(0.000, 0.999);
        size_t idx = 0;

        for (const auto& pixel : framebuffer) {
            byte_buffer[idx++] = static_cast<uint8_t>(256 * linear_to_srgb(intensity.clamp(pixel.x()))); // a linear to srgb function is reverse function of what windows apply 
            byte_buffer[idx++] = static_cast<uint8_t>(256 * linear_to_srgb(intensity.clamp(pixel.y()))); // when linear clamping happens( which we already accounted for, so we have to stop it by making a reverse function)
            byte_buffer[idx++] = static_cast<uint8_t>(256 * linear_to_srgb(intensity.clamp(pixel.z()))); // the function is in colour.hpp
        }

        int stride_bytes = Im_width * 3;
        int success = stbi_write_png(path.c_str(), Im_width, Im_height, 3, byte_buffer.data(), stride_bytes);

        if (!success) {
            cerr << "Error: Could not open output file: " << path << "\n";
            return;
        }


        clog << "\rDone.                 \n";
    }

private:

    int Im_height;
    double viewport_height;
    double viewport_width;
    double pixel_samples_scale;
    vec3 pixel_0_0;
    vec3 delta_u;
    vec3 delta_v;
    hittable_list world;
};