#include <stdio.h>
#include <winsock2.h>


#pragma comment(lib, "ws2_32.lib")

int main()
{
    WSADATA wsa;
    SOCKET client_sock;
    struct sockaddr_in server_addr;

    char buffer[1024];

    // 1. Winsock 시작
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // 2. 클라이언트 소켓 생성
    client_sock = socket(AF_INET, SOCK_STREAM, 0);

    // 3. 서버 주소 설정
    server_addr.sin_family = AF_INET;

    // 여기에 서버 컴퓨터의 IP 입력
    server_addr.sin_addr.s_addr =
        inet_addr("address");

    server_addr.sin_port = htons(8080);

    // 4. 서버 접속
    if (connect(
        client_sock,
        (struct sockaddr*)&server_addr,
        sizeof(server_addr)
    ) == SOCKET_ERROR)
    {
        printf("server disconnect!\n");

        closesocket(client_sock);
        WSACleanup();

        return 1;
    }

    printf("server connect!\n");

    // 5. 서버에게 메시지 전송
    send(
        client_sock,
        "Hello Server!",
        13,
        0
    );

    // 6. 서버의 응답 받기
    int len = recv(
        client_sock,
        buffer,
        sizeof(buffer) - 1,
        0
    );

    if (len > 0)
    {
        buffer[len] = '\0';

        printf("server : %s\n", buffer);
    }

    // 7. 종료
    closesocket(client_sock);
    WSACleanup();

    return 0;
}