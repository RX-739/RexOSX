#include <stdint.h>
#include "../limine/limine.h"

#define NULL ((void *)0)

// Framebuffer request
__attribute__((used, section(".limine_requests")))
static volatile struct limine_framebuffer_request framebuffer_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST,
    .revision = 0
};

// Font letters
const uint8_t font_H[7] = { 
    17, 17, 17,  31, 17, 17, 17
};
const uint8_t font_E[7] = {
    31, 16, 16, 30, 16, 16, 31
};
const uint8_t font_L[7] = {
    16, 16, 16, 16, 16, 16, 31
};
const uint8_t font_O[7] = {
    14, 17, 17, 31, 17, 17, 14
};
const uint8_t font_W[7] = {
    17, 17, 17, 21, 21, 21, 10
};
const uint8_t font_R[7] = {
    30, 17, 17, 30, 20, 18, 17
};
const uint8_t font_D[7] = {
    30, 17, 17, 17, 17, 17, 30
};
const uint8_t font_BANG[7] = {
    4, 4, 4, 4, 4, 0, 4
};

void put_pixel(
    struct limine_framebuffer *fb,
    int x,
    int y,
    uint32_t color
)
{
    if (x < 0 || y < 0 ||
        x >= fb->width || y >= fb->height)
        return;

    uint32_t *pixel = (uint32_t *)(
        (uint8_t *)fb->address +
        y * fb->pitch +
        x * 4
    );

    *pixel = color;

}

// Character drawing fucntion
void draw_char(
    struct limine_framebuffer *fb,
    int x,
    int y,
    const uint8_t character[7],
    uint32_t color
)
{
    int scale = 4;

    for (int row = 0; row < 7; row++)
    {
        for (int col = 0; col < 5; col++)
        {
            if (character[row] & (1 << (4 - col)))
            {
                for (int dy = 0; dy < scale; dy++ )
                {
                    for (int dx = 0; dx < scale; dx++)
                    {
                        put_pixel(
                            fb,
                            x + col * scale + dx,
                            y + row * scale + dy,
                            color
                        );
                    }
                }
            }
        }
    }
}

//Main Kernel
// kernel_main
void kernel_main(void)
{
    struct limine_framebuffer_response *response =
        framebuffer_request.response;

    if (response == NULL || response->framebuffer_count < 1)
        while (1) {}

    struct limine_framebuffer *framebuffer =
        response->framebuffers[0];

    // Get framebuffer info
    volatile uint64_t width = framebuffer->width;
    volatile uint64_t height = framebuffer->height;
    volatile uint64_t pitch = framebuffer->pitch;
    volatile uint16_t bpp = framebuffer->bpp;
    volatile uint8_t *address = framebuffer->address;

    //Red background
    for (uint64_t y = 0; y < height; y++)
    {
        for (uint64_t x = 0; x < width; x++)
        {
            uint32_t *pixel =
                (uint32_t *)(address + y * pitch + x * 4);

            *pixel = 0xFF0000;
        }
    }

    uint32_t white = 0xFFFFFF;

    draw_char (framebuffer, 50, 50, font_H, white);
    draw_char (framebuffer, 75, 50, font_E, white);
    draw_char (framebuffer, 100, 50, font_L, white);
    draw_char (framebuffer, 125, 50, font_L, white);
    draw_char (framebuffer, 150, 50, font_O, white);

    draw_char (framebuffer, 200, 50, font_W, white);
    draw_char (framebuffer, 225, 50, font_O, white);
    draw_char (framebuffer, 250, 50, font_R, white);
    draw_char (framebuffer, 275, 50, font_L, white);
    draw_char (framebuffer, 300, 50, font_D, white);
    draw_char (framebuffer, 325, 50, font_BANG, white);


    // Stop kernel
    while (1)
    {
    }
}