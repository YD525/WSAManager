#pragma once

#include"DeFine.h"
#include"ConvertHelper.cpp"
#include"ErrorLog.cpp"
#include"UIHelper.cpp"


class WSAServer
{
    private:

		

    public:
        sockaddr_in ServerAddress;
        SOCKET Server;
        Convert *OneConvert;
        MsgLog* OneMsg;
        bool CreatSucess = false;
        ListBox *InputListBox = NULL;

    WSAServer(int Port)
	{
        WORD SockVersion = MAKEWORD(2, 2);

        WSADATA WsaData;

        if (WSAStartup(SockVersion, &WsaData) != 0)
        {
            OneMsg->ShowError(L"WSA初始化失败");//连接失败返回信息
        }
        else
        {
            OneConvert = new Convert;

            Server = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

            if (Server == INVALID_SOCKET)
            {
                OneMsg->ShowError(L"创建TCP服务失败-INVALID_SOCKET");//连接失败返回信息
            }
            else
            {
                OneMsg->ShowNormal(L"以创建TCP服务!");//成功创建服务
                CreatSucess = true;
            }

            if (CreatSucess)
            {
                int Error = 0;
                ServerAddress.sin_family = AF_INET;
                ServerAddress.sin_port = htons(Port);
                ServerAddress.sin_addr.s_addr = INADDR_ANY;
                Error = ::bind(Server, (sockaddr*)&ServerAddress, sizeof(sockaddr_in));

                if (Error == SOCKET_ERROR)
                {
                    LPCWSTR ErrorStr = OneConvert->IntToLPCWSTR(WSAGetLastError());
                    std::wstring Merge = std::wstring(L"绑定端口失败 Code:") + ErrorStr;
                    OneMsg->ShowError(Merge.c_str());
                    return;
                }

                listen(Server, 5);

                if (Error == SOCKET_ERROR)
                {
                    LPCWSTR ErrorStr = OneConvert->IntToLPCWSTR(WSAGetLastError());
                    std::wstring Merge = std::wstring(L"监听失败 Code:") + ErrorStr;
                    OneMsg->ShowError(Merge.c_str());
                    return;
                }
            }
        }
	}

    void LoopService()
    {
        WSAEVENT ActionArray[WSA_MAXIMUM_WAIT_EVENTS];        // 事件对象数组
        SOCKET sockArray[WSA_MAXIMUM_WAIT_EVENTS];            // 事件对象数组对应的SOCKET句柄
        int EventCount = 0;                    // 事件对象数组的数量 

        WSAEVENT CreateHandle = ::WSACreateEvent();
        ::WSAEventSelect(Server, CreateHandle, FD_ACCEPT | FD_CLOSE);
        ActionArray[EventCount] = CreateHandle;
        sockArray[EventCount] = Server;
        EventCount++;

        InputListBox->AddText((LPARAM)_T("启动监听服务..."));
        InputListBox->ScrollToEnd();

        //InputListBox->RemoveAt(0);

        while (CreatSucess) 
        {
            int Offset = ::WSAWaitForMultipleEvents(EventCount, ActionArray, false, WSA_INFINITE, false);
            if (Offset == WSA_WAIT_IO_COMPLETION || Offset == WSA_WAIT_TIMEOUT) {
                //cout << "等待时发生错误！错误代码：" << WSAGetLastError() << endl;
                break;
            }
            Offset = Offset - WSA_WAIT_EVENT_0;
            WSANETWORKEVENTS Event;
            SOCKET sock = sockArray[Offset];
            ::WSAEnumNetworkEvents(sock, ActionArray[Offset], &Event);
            if (Event.lNetworkEvents & FD_ACCEPT) {
                if (Event.iErrorCode[FD_ACCEPT_BIT] == 0) {
                    if (EventCount >= WSA_MAXIMUM_WAIT_EVENTS) { //WSA_MAXIMUM_WAIT_EVENTS 是define默认的最大连接数量限制 你自己改int就行
                        //"连接数量过多 拒绝连接" 
                        continue;
                    }
                    sockaddr_in addr;
                    int len = sizeof(sockaddr_in);
                    SOCKET client = ::accept(sock, (sockaddr*)&addr, &len);
                    if (client != INVALID_SOCKET) {
                        //"接受了一个客户端连接 " << inet_ntoa(addr.sin_addr) << ":" << ntohs(addr.sin_port) << endl;
                        WSAEVENT eventNew = ::WSACreateEvent();
                        ::WSAEventSelect(client, eventNew, FD_READ | FD_CLOSE | FD_WRITE);
                        ActionArray[EventCount] = eventNew;
                        sockArray[EventCount] = client;
                        EventCount++;

                        std::wstring AddUserMsg;
                        AddUserMsg.append(_T("新的用户连接,当前连接数: "));
                        AddUserMsg.append(std::to_wstring(EventCount-1).c_str());
                        AddUserMsg.append(_T("最大限制数: "));
                        AddUserMsg.append(std::to_wstring(WSA_MAXIMUM_WAIT_EVENTS).c_str());

                        InputListBox->AddText((LPARAM)AddUserMsg.c_str());
                        InputListBox->ScrollToEnd();
                    }
                }
            }
            else if (Event.lNetworkEvents & FD_READ) {
                if (Event.iErrorCode[FD_READ_BIT] == 0) {
                    char Buffer[2500];//缓冲区大小
                    ZeroMemory(Buffer, 2500);
                    int RecvCount = ::recv(sock, Buffer, 2500, 0);//取消息数
                    if (RecvCount > 0)
                    {
                        std::string GetStr = RecvEvent(Buffer);
                        ::send(sock, GetStr.c_str(), GetStr.length(), 0);
                        
                        std::string GetRecvStr = Buffer;
                        std::string GetSendStr = GetStr;
                        std::wstring Line = OneConvert->to_wide_string("Recv:" + GetRecvStr + ",Send:" + GetSendStr+",MaxConnect:" + std::to_string(EventCount) +",64").c_str();
                        InputListBox->AddText((LPARAM)Line.c_str());
                        InputListBox->ScrollToEnd();
                    }
                }
            }
            else if (Event.lNetworkEvents & FD_CLOSE) {
                ::WSACloseEvent(ActionArray[Offset]);
                ::closesocket(sockArray[Offset]);

                //"一个客户端连接已经断开了连接";

                for (int j = Offset; j < EventCount - 1; j++) {
                    ActionArray[j] = ActionArray[j + 1];
                    sockArray[j] = sockArray[j + 1];
                }

                EventCount--;

                std::wstring AddUserMsg;
                AddUserMsg.append(_T("一个客户端断开了连接,当前连接数: "));
                AddUserMsg.append(std::to_wstring(EventCount-1).c_str());
                AddUserMsg.append(_T("最大限制数: "));
                AddUserMsg.append(std::to_wstring(WSA_MAXIMUM_WAIT_EVENTS).c_str());

                InputListBox->AddText((LPARAM)AddUserMsg.c_str());
                InputListBox->ScrollToEnd();
            }
            else if (Event.lNetworkEvents & FD_WRITE) {
                //cout << "一个客户端连接允许写入数据" << endl;
            }
        } // end while
        ::closesocket(Server);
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

	std::string RecvEvent(std::string Msg)//收发消息处理
	{
        std::string ReturnStr;

        if (Msg == "TestConnect")
        {
            ReturnStr = "ConnectSucess";

            return  ReturnStr;
        }

        if (Msg.find("OneClient IP:")!= std::string::npos)
        {
            return "RecvEnd";
        }

        if (Msg.find("DownLoad:") != std::string::npos)
        {
            byte TestFile[1024];
            TestFile[0] = '1';

            std::string GetOrder = OneConvert->Split(Msg, '>')[1];

            int Offset = atoi(GetOrder.c_str());

            int DownLoadSpeed = 100;//每次100个字节

            std::string ReturnStr = "";

            if (sizeof(TestFile) > ((Offset + 1)*DownLoadSpeed) + DownLoadSpeed)
            {
                byte ReturnFileBlock[10];

                if((Offset + 1) * DownLoadSpeed == DownLoadSpeed)
                {
                    Offset = 0;
                }
                else
                {
                    Offset = (Offset) * DownLoadSpeed;
                }

                for (int i = Offset; i < Offset + DownLoadSpeed; i++)
                {
                    ReturnStr += std::to_string(((int)TestFile[i])) + ",";
                }
                //返回给客户端请求的指定块数 
                
                return ReturnStr;
            }
            else
            {
                return "Send File Sucess!";
            }
        }

        time_t Now = time(NULL);
        tm* GetTime = localtime(&Now);

        std::string DateTime = std::to_string(GetTime->tm_year + 1900) + "/" + std::to_string(GetTime->tm_mon + 1) + "/" + std::to_string(GetTime->tm_mday) + " " + std::to_string(GetTime->tm_hour) + ":" + std::to_string(GetTime->tm_min) + ":" + std::to_string(GetTime->tm_sec);

        return DateTime + "-> Server Send:" + Msg;
	}


};