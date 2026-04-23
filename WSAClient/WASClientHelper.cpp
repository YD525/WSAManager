#pragma once

#include "DeFine.h"
#include "ConvertHelper.cpp"
#include "ErrorLog.cpp"
#include "UIHelper.cpp"
#include "UserConfig.cpp"

class WSAMClient
{

public:

    int Port = 0;
    sockaddr_in ClientAddress;
    SOCKET Client;
    Convert* OneConvert;
    MsgLog* OneMsg;
    bool CreatSucess = false;
    ListBox* InputListBox = NULL;

    WSAMClient(std::string Address,int Port)
    {
        this->Port = Port;

        WORD SockVersion = MAKEWORD(2, 2);

        WSADATA WsaData;

        if (WSAStartup(SockVersion, &WsaData) != 0)
        {
            OneMsg->ShowError(L"WSA初始化失败");//连接失败返回信息
        }
        else
        {
            Client = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

            if (Client == INVALID_SOCKET)
            {
                printf("invalid socket!");
            }
            else
            {
                ClientAddress.sin_family = AF_INET;

                ClientAddress.sin_port = htons(Port);

                ClientAddress.sin_addr.S_un.S_addr = inet_addr(Address.c_str());

                if (connect(Client, (sockaddr*)&ClientAddress, sizeof(ClientAddress)) == SOCKET_ERROR)
                { 
                    OneMsg->ShowError(L"无法连接到服务端!");

                    closesocket(Client);
                }
                else
                {
                    CreatSucess = true;
                    char* CurrentAddress;

                    SysConfig *OneConfig = new SysConfig();
                   
                    SendMsgToServer("OneClient IP:"+ OneConfig->IPAddress,TRUE);

                    delete OneConfig;
                    OneConfig = 0;
                }
            }
        }
    }


    bool SendMsgToServer(std::string Msg,bool IsInit=false)
    {
        if (CreatSucess)
        {
            const char* SendData;

            SendData = Msg.c_str();

            send(Client, SendData, strlen(SendData), 0);

            char ReturnData[255];

            int Offset = recv(Client, ReturnData, 255, 0);

            if (Offset > 0) 
            {
                ReturnData[Offset] = 0x00;

                if (!IsInit)
                {
                    std::string SendStr = Msg;
                    std::string RecvStr = ReturnData;
                    std::wstring Line = OneConvert->to_wide_string("Send:" + SendStr + ",Recv:" + RecvStr).c_str();

                    InputListBox->AddText((LPARAM)Line.c_str());
                    InputListBox->ScrollToEnd();
                }
                else
                {
                    OneMsg->ShowNormal(TEXT("以成功建立初次通讯!"));
                }

                return true;
            }
        }

        return false;
    }

    void SendMsgToServer(std::string Msg,std::string* ReturnMsg)
    {
        if (CreatSucess)
        {
            const char* SendData;

            SendData = Msg.c_str();

            send(Client, SendData, strlen(SendData), 0);

            char ReturnData[2048];

            int Offset = recv(Client, ReturnData, 2048, 0);

            if (Offset > 0)
            {
                ReturnData[Offset] = 0x00;

                std::string Msg = ReturnData;

                *ReturnMsg = Msg;
            }
        }
    }

    void Close()
    {
        CreatSucess = false;

        delete OneConvert;
        OneConvert = 0;
        delete OneMsg;
        OneMsg = 0;

        if (InputListBox != NULL)
        {
            delete InputListBox;
        }

        WSACleanup();
    }
};