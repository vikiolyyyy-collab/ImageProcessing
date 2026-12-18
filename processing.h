#pragma once

void processParallel(const unsigned char* image, unsigned char* result,
                     int width, int height, int mode, int radius,
                     int threadCount);

void processSequential(const unsigned char* image, unsigned char* result,
                       int width, int height, int mode, int radius);
