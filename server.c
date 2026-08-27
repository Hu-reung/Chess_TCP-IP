#include <stdio.h>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

int main()
{
    WSADATA wsa;
    SOCKET server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;

    int client_size = sizeof(client_addr);
    char buffer[1024];

    // 1. Winsock 시작
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // 2. 서버 소켓 생성
    server_sock = socket(AF_INET, SOCK_STREAM, 0);

    // 3. 서버 주소 설정
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // 4. bind
    bind(
        server_sock,
        (struct sockaddr*)&server_addr,
        sizeof(server_addr)
    );

    // 5. listen
    listen(server_sock, 5);

    printf("server start!\n");
    printf("client waiting...\n");

    // 6. 클라이언트 접속을 계속 받음
    while (1)
    {
        client_sock = accept(
            server_sock,
            (struct sockaddr*)&client_addr,
            &client_size
        );

        printf("client connect!\n");

        // 7. 클라이언트 메시지 받기
        int len = recv(
            client_sock,
            buffer,
            sizeof(buffer) - 1,
            0
        );

        if (len > 0)
        {
            buffer[len] = '\0';

            printf("client : %s\n", buffer);

            // 8. 응답
            send(
                client_sock,
                "Hello Client!",
                13,
                0
            );
        }

        closesocket(client_sock);
    }

    // 실제로는 while 때문에 여기까지 오지 않음
    closesocket(server_sock);
    WSACleanup();

    return 0;
}