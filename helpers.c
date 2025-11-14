#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; ++i)
    {
        for (int j = 0; j < width; ++j)
        {
            double sum = image[i][j].rgbtBlue + image[i][j].rgbtGreen + image[i][j].rgbtRed;
            double avg = sum / 3.0;
            avg = round(avg);
            image[i][j].rgbtBlue = image[i][j].rgbtRed = image[i][j].rgbtGreen = avg;
        }
    }
    return;
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; ++i)
    {
        for (int j = 0; j < width; ++j)
        {
            double red = .393 * image[i][j].rgbtRed + .769 * image[i][j].rgbtGreen +
                         .189 * image[i][j].rgbtBlue;
      double green = .349 * image[i][j].rgbtRed + .686 * image[i][j].rgbtGreen + .168 * image[i][j].rgbtBlue;
            double blue = .272 * image[i][j].rgbtRed + .534 * image[i][j].rgbtGreen + .131 * image[i][j].rgbtBlue;

            red = round(red);
            green = round(green);
            blue = round(blue);

            if (red > 255)
            {
                red = 255;
            }
            if (green > 255)
            {
                green = 255;
            }
            if (blue > 255)
            {
                blue = 255;
            }

            image[i][j].rgbtRed = red;
            image[i][j].rgbtGreen = green;
            image[i][j].rgbtBlue = blue;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; ++i)
    {
        for (int j = 0; j < width / 2; ++j)
        {
            RGBTRIPLE temp = image[i][j];
            image[i][j] = image[i][width - 1 - j];
            image[i][width - 1 - j] = temp;
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{

    RGBTRIPLE copy[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; ++i)
    {

        for (int j = 0; j < width; ++j)
        {
                   double Blue = 0.0;
                   double Green = 0.0;
                   double Red = 0.0;
                   double counter = 1.0;

                    Blue += copy[i][j].rgbtBlue;
                    Green += copy[i][j].rgbtGreen;
                    Red += copy[i][j].rgbtRed;

                    if ((j - 1) >= 0)
                    {
                          Blue += copy[i][j - 1].rgbtBlue;
                          Green += copy[i][j - 1].rgbtGreen;
                          Red += copy[i][j - 1].rgbtRed;
                          counter += 1.0;
                    }

                    if ((j + 1) < width)
                    {
                        Blue += copy[i][j + 1].rgbtBlue;
                        Green += copy[i][j + 1].rgbtGreen;
                        Red += copy[i][j + 1].rgbtRed;
                        counter += 1.0;
                    }

                     if ((i - 1) >= 0)
                     {
                             Blue += copy[i - 1][j].rgbtBlue;
                             Green += copy[i - 1][j].rgbtGreen;
                             Red += copy[i - 1][j].rgbtRed;
                             counter += 1.0;

                        if ((j - 1) >= 0)
                        {

                             Blue += copy[i - 1][j-1].rgbtBlue;
                             Green += copy[i - 1][j-1].rgbtGreen;
                             Red += copy[i - 1][j-1].rgbtRed;
                             counter += 1.0;
                         }

                         if ((j + 1) < width)
                         {
                             Blue += copy[i - 1][j+1].rgbtBlue;
                             Green += copy[i - 1][j+1].rgbtGreen;
                             Red += copy[i - 1][j+1].rgbtRed;
                             counter += 1.0;
                         }
                    }
                    if ((i + 1) < height)
                    {
                         Blue += copy[i + 1][j].rgbtBlue;
                         Green += copy[i + 1][j].rgbtGreen;
                         Red += copy[i + 1][j].rgbtRed;
                         counter += 1.0;

                        if (j - 1 >= 0)
                        {
                             Blue += copy[i + 1][j - 1].rgbtBlue;
                             Green += copy[i + 1][j - 1].rgbtGreen;
                             Red += copy[i + 1][j - 1].rgbtRed;
                             counter += 1.0;
                        }

                          if ((j + 1) < width)
                         {
                             Blue += copy[i + 1][j + 1].rgbtBlue;
                             Green += copy[i + 1][j + 1].rgbtGreen;
                             Red += copy[i + 1][j + 1].rgbtRed;
                             counter += 1.0;
                         }
                    }

            image[i][j].rgbtBlue = round(Blue / counter);
            image[i][j].rgbtGreen = round(Green / counter);
            image[i][j].rgbtRed = round(Red / counter);
            }
         }

    return;
}
