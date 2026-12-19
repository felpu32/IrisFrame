#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <linux/videodev2.h>
#include <SDL2/SDL.h>


struct buffer {
    void *start;
    size_t length;
};


int main(void) {
    int fd = open("/dev/video0", O_RDWR);

    if (fd == -1) {
        perror("Erro ao abrir dispositivo");
        return 1;
    }
    struct buffer *buffers;
    int bytes_per_line = 2560;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("Erro ao inicializar o SDL: %s\n", SDL_GetError());
        close(fd);
        return 1;
    }



    SDL_Window *window = SDL_CreateWindow(
        "Placa de Captura",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        1280,
        720,SDL_WINDOW_SHOWN);
    SDL_Renderer *render = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED);
    int running = 1;
    SDL_Event event;


    //placa de captura


    struct v4l2_format fmt = {0};

    fmt.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    fmt.fmt.pix.width = 1280;
    fmt.fmt.pix.height = 720;
    fmt.fmt.pix.pixelformat = V4L2_PIX_FMT_YUYV;
    fmt.fmt.pix.field = V4L2_FIELD_NONE;
    if (ioctl(fd, VIDIOC_S_FMT, &fmt) == -1)
    {
        perror("Erro ao configurar formato");
        return 1;
    }
    bytes_per_line = fmt.fmt.pix.bytesperline;
    struct v4l2_requestbuffers req = {0};
    req.count = 4;
    req.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    req.memory = V4L2_MEMORY_MMAP;
    if (ioctl(fd, VIDIOC_REQBUFS, &req) == -1)
    {
        perror("Erro ao solicitar buffers");
        return 1;
    }

    buffers = calloc(req.count, sizeof(*buffers));
    if (buffers == NULL) {
        printf("Erro ao alocar buffers");
        return 1;
    }

    for (unsigned int i = 0; i < req.count; i++) {
        struct v4l2_buffer buf = {0};
        buf.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        buf.memory = V4L2_MEMORY_MMAP;
        buf.index = i;
        if (ioctl(fd, VIDIOC_QUERYBUF, &buf) == -1)
        {
            perror("Erro ao consultar buffer");
            return 1;
        }

        buffers[i].length = buf.length;
        buffers[i].start = mmap(NULL, buf.length, PROT_READ | PROT_WRITE, MAP_SHARED, fd, buf.m.offset);
        if (buffers[i].start == MAP_FAILED)
        {
            perror("Erro no mmap");
            return 1;
        }
        if (ioctl(fd, VIDIOC_QBUF, &buf) == -1)
        {
            perror("Erro ao colocar buffer na fila");
            return 1;
        }
    }
    enum v4l2_buf_type type = V4L2_BUF_TYPE_VIDEO_CAPTURE;

    if (ioctl(fd, VIDIOC_STREAMON, &type) == -1)
    {
        perror("Erro ao iniciar captura");
        return 1;
    }


    SDL_Texture *texture = SDL_CreateTexture(
            render,
            SDL_PIXELFORMAT_YUY2,
            SDL_TEXTUREACCESS_STREAMING,
            1280,
            720);


        while (running)
        {
            while (SDL_PollEvent(&event))
            {
                if (event.type == SDL_QUIT)
                {
                    running = 0;

                }
            }


            struct v4l2_buffer buf = {0};

            buf.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
            buf.memory = V4L2_MEMORY_MMAP;

            if (ioctl(fd, VIDIOC_DQBUF, &buf) == -1)
            {
                perror("Erro ao receber frame");
                break;
            }

            uint8_t *frameData = buffers[buf.index].start;

            SDL_UpdateTexture(
                texture,
                NULL,
                frameData,
                bytes_per_line);



            SDL_SetRenderDrawColor(render, 30, 30, 30, 255);
            SDL_RenderClear(render);
            SDL_RenderCopy(render, texture, NULL, NULL);
            SDL_RenderPresent(render);
            if (ioctl(fd, VIDIOC_QBUF, &buf) == -1)
            {
                perror("Erro ao devolver buffer");
                break;
            }

        }
    SDL_DestroyTexture(texture);
        SDL_DestroyRenderer(render);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 0;
}

