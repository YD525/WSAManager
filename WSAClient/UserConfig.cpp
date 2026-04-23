
#include"DeFine.h"

class SysConfig
{
   
public:

    std::string IPAddress;

    SysConfig()
    {
        char CurrentAddress[255];

        get_local_ip_using_create_socket(CurrentAddress);

        std::string GetAdd(CurrentAddress);

        IPAddress = GetAdd;
    }

    int get_local_ip_using_create_socket(char* str_ip)
    {
        int status = 0;
        int af = AF_INET;
        int sock_fd = socket(AF_INET, SOCK_DGRAM, 0);
        struct sockaddr_in remote_addr;
        struct sockaddr_in local_addr;
        char* local_ip = NULL;

        remote_addr.sin_family = AF_INET;
        remote_addr.sin_port = htons(53);
        remote_addr.sin_addr.s_addr = inet_addr("1.1.1.1");

        int len = sizeof(struct sockaddr_in);

        status = connect(sock_fd, (struct sockaddr*)&remote_addr, len);
        if (status != 0) {
            printf("connect err \n");
        }

        len = sizeof(struct sockaddr_in);
        getsockname(sock_fd, (struct sockaddr*)&local_addr, &len);

        local_ip = inet_ntoa(local_addr.sin_addr);
        if (local_ip)
        {
            strcpy(str_ip, local_ip);
        }
        return status;
    }
};