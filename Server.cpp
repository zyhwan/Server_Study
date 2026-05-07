#define _WINSOCK_DEPRECATED_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#define BUFFERSIZE			10

#include <iostream>
#include <WinSock2.h>
#include <fstream>
#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main()
{
	WSAData wsaData;

	int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (result != 0)
	{
		cout << "WSAStartup Error" << GetLastError() << endl;
		exit(-1);
	}

	SOCKET ListenSocket = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (ListenSocket == INVALID_SOCKET)
	{
		cout << "Socket Error" << WSAGetLastError() << endl;
		exit(-1);
	}

	SOCKADDR_IN ListenSockAddr;
	memset(&ListenSockAddr, 0, sizeof(ListenSockAddr)); //불확정 쓰레기 값을 초기화 해줘야한다.
	ListenSockAddr.sin_family = AF_INET; //IPv4로 지정.
	ListenSockAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
	ListenSockAddr.sin_port = htons(1234);

	int Result = bind(ListenSocket, (SOCKADDR*)&ListenSockAddr, sizeof(ListenSockAddr));
	if (Result == SOCKET_ERROR)
	{
		cout << "Bind Error" << WSAGetLastError() << endl;
		exit(-1);
	}

	Result = listen(ListenSocket, SOMAXCONN);
	if (Result == SOCKET_ERROR)
	{
		cout << "listen Error" << WSAGetLastError() << endl;
		exit(-1);
	}

	SOCKADDR_IN ClientSockAddr;
	memset(&ClientSockAddr, 0, sizeof(ClientSockAddr)); //초기화 해줘야한다.
	int LengthClientSockAddr = sizeof(ClientSockAddr);

	char Buffer[BUFFERSIZE + 1];
	SOCKET ClientSocket = accept(ListenSocket, (SOCKADDR*)&ClientSockAddr, &LengthClientSockAddr);

	if (ClientSocket == INVALID_SOCKET)
	{
		cout << "accept Error" << WSAGetLastError() << endl;
		exit(-1);
	}
	
	while (true)
	{

		int RecvLength = recv(ClientSocket, Buffer, BUFFERSIZE, 0);

		if (RecvLength == 0) //정상 종료. 상대방이 전화 끊은거임.
		{
			cout << "disconnect" << endl;
			exit(-1);
		}
		else if (RecvLength < 0) //에러 
		{
			cout << "Recv Error" << WSAGetLastError() << endl;
			exit(-1);
		}

		Buffer[BUFFERSIZE] = '\0';

		cout << "클라이언트 데이터 : " << Buffer << endl;

		//덧셈 연산 로직
		int num1, num2;
		char op;

		if (sscanf(Buffer, "%d %c %d", &num1, &op, &num2) == 3)
		{
			int result = 0;
			if (op == '+')
			{
				result = num1 + num2;
			}
			memset(Buffer, 0, BUFFERSIZE); // 기존 버퍼 초기화
			sprintf(Buffer, "%d", result);

			cout << num1 << " " << op << " " << num2 << " 계산 결과: " << result << endl;
		}

		int SendLenght = send(ClientSocket, Buffer, BUFFERSIZE, 0);

		if (SendLenght == 0) //정상 종료. 상대방이 전화 끊은거임.
		{
			cout << "send disconnect" << endl;
			exit(-1);
		}
		else if (SendLenght < 0) //에러 
		{
			cout << "send Error" << WSAGetLastError() << endl;
			exit(-1);
		}
	}
	closesocket(ClientSocket);

	closesocket(ListenSocket);
	WSACleanup();
	return 0;
}