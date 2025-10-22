
// /**
//  * @file main
//  *
//  */

// /*********************
//  *      INCLUDES
//  *********************/
// #define _DEFAULT_SOURCE /* needed for usleep() */
// #include <unistd.h>
// #define SDL_MAIN_HANDLED /*To fix SDL's "undefined reference to WinMain" issue*/
// #include <SDL2/SDL.h>
// #include "lvgl/lvgl.h"
// #include "lv_drivers/sdl/sdl.h"
// #include "ui/ui.h"

// /*********************
//  *      DEFINES
//  *********************/

// /**********************
//  *      TYPEDEFS
//  **********************/

// /**********************
//  *  STATIC PROTOTYPES
//  **********************/
// static void hal_init(void);

// /**********************
//  *  STATIC VARIABLES
//  **********************/

// /**********************
//  *      MACROS
//  **********************/

// /**********************
//  *   GLOBAL FUNCTIONS
//  **********************/

// /*********************
//  *      DEFINES
//  *********************/

// /**********************
//  *      TYPEDEFS
//  **********************/

// /**********************
//  *      VARIABLES
//  **********************/

// /**********************
//  *  STATIC PROTOTYPES
//  **********************/

// /**********************
//  *   GLOBAL FUNCTIONS
//  **********************/

// int main(int argc, char **argv)
// {
//   (void)argc; /*Unused*/
//   (void)argv; /*Unused*/

//   /*Initialize LVGL*/
//   lv_init();

//   /*Initialize the HAL (display, input devices, tick) for LVGL*/
//   hal_init();

//   ui_init();

//   while(1) {
//       /* Periodically call the lv_task handler.
//        * It could be done in a timer interrupt or an OS task too.*/
//       lv_timer_handler();
//       usleep(5 * 1000);
//   }

//   return 0;
// }

// /**********************
//  *   STATIC FUNCTIONS
//  **********************/

// /**
//  * Initialize the Hardware Abstraction Layer (HAL) for LVGL
//  */
// static void hal_init(void)
// {
//   /* Use the 'monitor' driver which creates window on PC's monitor to simulate a display*/
//   sdl_init();

//   /*Create a display buffer*/
//   static lv_color_t buf[SDL_HOR_RES * SDL_VER_RES];
//   static lv_disp_draw_buf_t disp_draw_buf;
//   lv_disp_draw_buf_init(&disp_draw_buf, buf, NULL, SDL_HOR_RES * SDL_VER_RES);

//   /*Create a display*/
//   static lv_disp_drv_t disp_drv;
//   lv_disp_drv_init(&disp_drv); /*Basic initialization*/
//   disp_drv.draw_buf = &disp_draw_buf;
//   disp_drv.flush_cb = sdl_display_flush;
//   disp_drv.hor_res = SDL_HOR_RES;
//   disp_drv.ver_res = SDL_VER_RES;
//   lv_disp_drv_register(&disp_drv);

//   /* Add a mouse as input device */
//   static lv_indev_drv_t indev_drv;
//   lv_indev_drv_init(&indev_drv); /*Basic initialization*/
//   indev_drv.type = LV_INDEV_TYPE_POINTER;
//   indev_drv.read_cb = sdl_mouse_read;
//   lv_indev_drv_register(&indev_drv);
// }



/**
 * @file main
 *
 */

/*********************
 *      INCLUDES
 *********************/
#define _DEFAULT_SOURCE /* needed for usleep() */
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <linux/fb.h>
#include <sys/ioctl.h>
#include <stdio.h>
#include <string.h>
#include "lvgl/lvgl.h"
#include "ui/ui.h"

#include "lv_drivers/display/fbdev.h"
#include "lv_drivers/indev/evdev.h"


/*********************
 *      DEFINES
 *********************/
#define FBDEV_PATH "/dev/fb0"
#define EVDEV_PATH "/dev/input/event0"

/* Display settings */
#define DISP_HOR_RES 1024
#define DISP_VER_RES 600
#define DISP_BUF_SIZE (DISP_HOR_RES * DISP_VER_RES / 10)

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static int hal_init(void);
static void hal_cleanup(void);
static void fbdev_flush(lv_display_t * disp, const lv_area_t * area, uint8_t * color_p);

/**********************
 *  STATIC VARIABLES
 **********************/
static int fb_fd = -1;
static char *fb_mem = NULL;
static struct fb_var_screeninfo vinfo;
static struct fb_fix_screeninfo finfo;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *      VARIABLES
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

int main(int argc, char **argv)
{
  (void)argc; /*Unused*/
  (void)argv; /*Unused*/

  printf("Starting LVGL application...\n");

  /*Initialize LVGL*/
  lv_init();
  printf("LVGL initialized\n");

  /*Initialize the HAL (display, input devices, tick) for LVGL*/
  if (hal_init() != 0) {
    printf("ERROR: HAL initialization failed\n");
    return -1;
  }

  printf("HAL initialized successfully\n");

  /* Initialize UI with error checking */
  ui_init();
  printf("UI initialized\n");

  printf("Entering main loop...\n");
  while(1) {
      /* Periodically call the lv_task handler.
       * It could be done in a timer interrupt or an OS task too.*/
      lv_timer_handler();
      usleep(5 * 1000);
      
      /* Tell LVGL how much time has elapsed */
      lv_tick_inc(5);
  }

  /* Cleanup on exit (though we never reach here) */
  hal_cleanup();
  return 0;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

/**
 * Initialize the Hardware Abstraction Layer (HAL) for LVGL
 * Returns 0 on success, -1 on failure
 */
static int hal_init(void)
{
  /* Create a display buffer */
  static lv_color_t buf[DISP_BUF_SIZE];
  static lv_display_t * disp;
  
  /* Open framebuffer device */
  fb_fd = open(FBDEV_PATH, O_RDWR);
  if (fb_fd < 0) {
    printf("Error: Cannot open framebuffer device %s\n", FBDEV_PATH);
    printf("Make sure framebuffer is enabled in kernel and /dev/fb0 exists\n");
    return -1;
  }
  
  /* Get framebuffer information */
  if (ioctl(fb_fd, FBIOGET_VSCREENINFO, &vinfo) < 0) {
    printf("Error: Cannot get variable screen info\n");
    close(fb_fd);
    fb_fd = -1;
    return -1;
  }
  
  if (ioctl(fb_fd, FBIOGET_FSCREENINFO, &finfo) < 0) {
    printf("Error: Cannot get fixed screen info\n");
    close(fb_fd);
    fb_fd = -1;
    return -1;
  }
  
  printf("Framebuffer: %dx%d, %d bpp\n", vinfo.xres, vinfo.yres, vinfo.bits_per_pixel);
  
  /* Validate framebuffer parameters */
  if (vinfo.xres <= 0 || vinfo.yres <= 0 || vinfo.bits_per_pixel <= 0) {
    printf("Error: Invalid framebuffer parameters\n");
    close(fb_fd);
    fb_fd = -1;
    return -1;
  }
  
  /* Map framebuffer to memory */
  fb_mem = (char*)mmap(0, finfo.smem_len, PROT_READ | PROT_WRITE, MAP_SHARED, fb_fd, 0);
  if (fb_mem == MAP_FAILED) {
    printf("Error: Cannot map framebuffer to memory\n");
    close(fb_fd);
    fb_fd = -1;
    return -1;
  }
  
  /* Create a display */
  disp = lv_display_create(vinfo.xres, vinfo.yres);
  if (disp == NULL) {
    printf("Error: Failed to create LVGL display\n");
    munmap(fb_mem, finfo.smem_len);
    close(fb_fd);
    fb_fd = -1;
    fb_mem = NULL;
    return -1;
  }
  
  lv_display_set_flush_cb(disp, fbdev_flush);
  lv_display_set_buffers(disp, buf, NULL, sizeof(buf), LV_DISPLAY_RENDER_MODE_PARTIAL);
  
  printf("LVGL display initialized: %dx%d\n", vinfo.xres, vinfo.yres);
  return 0;
}

// static int hal_init(void)
// {
//     static lv_color_t buf[DISP_BUF_SIZE];
//     static lv_display_t *disp;

//     /* Framebuffer init (fbdev) */
//     fbdev_init();
//     disp = lv_display_create(1024, 600);
//     lv_display_set_flush_cb(disp, fbdev_flush);
//     lv_display_set_buffers(disp, buf, NULL, sizeof(buf), LV_DISPLAY_RENDER_MODE_PARTIAL);

//     /* Input device init (evdev) */
//     evdev_init();
//     lv_indev_t *indev = lv_indev_create();
//     lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
//     lv_indev_set_read_cb(indev, evdev_read);

//     printf("LVGL v9 initialized with fbdev + evdev\n");
//     return 0;
// }

/**
 * Flush function for framebuffer display
 */
static void fbdev_flush(lv_display_t * disp, const lv_area_t * area, uint8_t * color_p)
{
  if (fb_mem == NULL || fb_fd < 0) {
    lv_display_flush_ready(disp);
    return;
  }
  
  int32_t x1 = area->x1;
  int32_t y1 = area->y1;
  int32_t x2 = area->x2;
  int32_t y2 = area->y2;
  
  /* Bounds checking */
  if (x1 < 0 || y1 < 0 || x2 >= vinfo.xres || y2 >= vinfo.yres) {
    printf("Warning: Area out of bounds (%d,%d)-(%d,%d), display size (%d,%d)\n", 
           x1, y1, x2, y2, vinfo.xres, vinfo.yres);
    lv_display_flush_ready(disp);
    return;
  }
  
  int32_t width = x2 - x1 + 1;
  int32_t height = y2 - y1 + 1;
  
  if (width <= 0 || height <= 0) {
    lv_display_flush_ready(disp);
    return;
  }
  
  /* Calculate framebuffer position */
  int32_t fb_offset = (y1 * vinfo.xres + x1) * (vinfo.bits_per_pixel / 8);
  
  /* Validate offset */
  if (fb_offset < 0 || fb_offset >= finfo.smem_len) {
    printf("Warning: Invalid framebuffer offset %d, buffer size %d\n", fb_offset, finfo.smem_len);
    lv_display_flush_ready(disp);
    return;
  }
  
  /* Copy pixel data to framebuffer with bounds checking */
  for (int32_t y = 0; y < height; y++) {
    int32_t line_offset = fb_offset + (y * vinfo.xres * (vinfo.bits_per_pixel / 8));
    int32_t line_size = width * (vinfo.bits_per_pixel / 8);
    
    /* Check if we're within bounds */
    if (line_offset + line_size <= finfo.smem_len) {
      memcpy(fb_mem + line_offset,
             color_p + (y * width * (vinfo.bits_per_pixel / 8)),
             line_size);
    } else {
      printf("Warning: Line %d would exceed framebuffer bounds\n", y);
      break;
    }
  }
  
  /* Mark the area as flushed */
  lv_display_flush_ready(disp);
}

/**
 * Cleanup function for HAL resources
 */
static void hal_cleanup(void)
{
  if (fb_mem != NULL && fb_mem != MAP_FAILED) {
    munmap(fb_mem, finfo.smem_len);
    fb_mem = NULL;
  }
  
  if (fb_fd >= 0) {
    close(fb_fd);
    fb_fd = -1;
  }
}
