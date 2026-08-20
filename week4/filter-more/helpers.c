#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    long double b, g, r;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            b = image[i][j].rgbtBlue;
            g = image[i][j].rgbtGreen;
            r = image[i][j].rgbtRed;
            int grey = round((r + b + g) / 3);
            image[i][j].rgbtBlue = grey;
            image[i][j].rgbtGreen = grey;
            image[i][j].rgbtRed = grey;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width / 2; j++) {
            RGBTRIPLE t = image[i][j];
            image[i][j] = image[i][width - 1 - j];
            image[i][width - 1 - j] = t;
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE new_image[height][width];
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            long double r = 0, g = 0, b = 0;
            int count = 0;
            for (int k = i - 1; k <= i + 1; k++) {
                if (!(k >= 0 && k < height)) continue;
                for (int l = j - 1; l <= j + 1; l++) {
                    if (!(l >= 0 && l < width)) continue;
                    r += image[k][l].rgbtRed;
                    b += image[k][l].rgbtBlue;
                    g += image[k][l].rgbtGreen;
                    count++;
                }
            }

            r /= count;
            b /= count;
            g /= count;
            new_image[i][j].rgbtBlue = round(b);
            new_image[i][j].rgbtGreen = round(g);
            new_image[i][j].rgbtRed = round(r);
        }
    }
    
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            image[i][j] = new_image[i][j];
        }
    }
    return;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    int gx[3][3] = {
        {-1, 0, 1},
        {-2, 0, 2},
        {-1, 0, 1},
    };
    int gy[3][3] = {
        {-1, -2, -1},
        {0, 0, 0},
        {1, 2, 1},
    };

    RGBTRIPLE new_image[height][width];
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            long double r = 0, b = 0, g = 0;
            long double gx_r = 0, gy_r = 0, gx_g = 0, gy_g = 0, gx_b = 0, gy_b = 0;
            for (int k = i - 1; k <= i + 1; k++) {
                if (!(k >= 0 && k < height)) continue;
                for (int l = j - 1; l <= j + 1; l++) {
                    if (!(l >= 0 && l < width)) continue;
                    gx_r += gx[k - (i - 1)][l - (j - 1)] * image[k][l].rgbtRed;
                    gx_g += gx[k - (i - 1)][l - (j - 1)] * image[k][l].rgbtGreen;
                    gx_b += gx[k - (i - 1)][l - (j - 1)] * image[k][l].rgbtBlue;
                    gy_r += gy[k - (i - 1)][l - (j - 1)] * image[k][l].rgbtRed;
                    gy_g += gy[k - (i - 1)][l - (j - 1)] * image[k][l].rgbtGreen;
                    gy_b += gy[k - (i - 1)][l - (j - 1)] * image[k][l].rgbtBlue;
                }
            }

            r = pow(gx_r * gx_r + gy_r * gy_r, 0.5);
            if (r < 0) r = 0;
            if (r > 255) r = 255;

            g = pow(gx_g * gx_g + gy_g * gy_g, 0.5);
            if (g < 0) r = 0;
            if (g > 255) g = 255;

            b = pow(gx_b * gx_b + gy_b * gy_b, 0.5);
            if (b < 0) b = 0;
            if (b > 255) b = 255;

            new_image[i][j].rgbtBlue = round(b);
            new_image[i][j].rgbtGreen = round(g);
            new_image[i][j].rgbtRed = round(r);
        }
    }

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            image[i][j] = new_image[i][j];
        }
    }
    return;
}