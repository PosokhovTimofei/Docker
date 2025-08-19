#include <fcgiapp.h>
#include <stdio.h>

#define SOCKET_PATH "127.0.0.1:8080"

int main() {
    FCGX_Request request;

    if (FCGX_Init() != 0) {
        fprintf(stderr, "Ошибка инициализации FastCGI\n");
        return 1;
    }

    if (FCGX_InitRequest(&request, 0, 0) != 0) {
        fprintf(stderr, "Ошибка инициализации запроса FastCGI\n");
        return 1;
    }

    while (FCGX_Accept_r(&request) == 0) {
        FCGX_FPrintF(request.out,
                     "Content-type: text/html\r\n\r\n"
                     "<html><head><title>FastCGI</title></head>"
                     "<body><h1>Hello World!</h1></body></html>");
        FCGX_Finish_r(&request);
    }

    return 0;
}
