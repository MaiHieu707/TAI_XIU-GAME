#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h>

void NẠP_TIỀN(int *CASH);
void ĐẶT_CƯỢC(char CỬA_CHỌN[], int *CASH, int *TIỀN_CƯỢC);
int RAN_DICE(void);
int SUM(int DICE1, int DICE2, int DICE3);
void ĐIỀU_KIỆN(char CỬA_VÀO[], int DICE1, int DICE2, int DICE3, int SUM_DICE);
void KẾT_LUẬN(char CỬA_CHỌN[], char CỬA_VÀO[], int *CASH, int *TIỀN_CƯỢC);
void PRINT_DICE(int DICE1, int DICE2, int DICE3);

int main ()
{   
    srand(time(NULL));
    int CASH = 0;
    NẠP_TIỀN(&CASH);

    int TIỀN_CƯỢC;
    char CỬA_CHỌN [20];
    char CỬA_VÀO[20];

    while (CASH > 0)
    {
        printf("\n");
        ĐẶT_CƯỢC(CỬA_CHỌN, &CASH, &TIỀN_CƯỢC);
        printf("\n");

        int DICE1 = RAN_DICE();
        int DICE2 = RAN_DICE();
        int DICE3 = RAN_DICE();
        PRINT_DICE(DICE1, DICE2, DICE3);

        int SUM_DICE = SUM(DICE1, DICE2, DICE3);
        printf("\n");

        ĐIỀU_KIỆN(CỬA_VÀO, DICE1, DICE2, DICE3, SUM_DICE);
        printf("\n");

        KẾT_LUẬN(CỬA_CHỌN, CỬA_VÀO, &CASH, &TIỀN_CƯỢC);
    }

    printf("\n");
    printf("CHÁY TÚI !!!");
    return 0;
}

void NẠP_TIỀN(int *CASH)
{
    while(1)
    {
        printf("NẠP TIỀN: ");
        scanf("%d", &*CASH);

        if(*CASH <= 0)
        {
            printf("NẠP TIỀN KO THÀNH CÔNG!!!\n\n");
        }
        else
        {
            break;
        }
    }
}

void ĐẶT_CƯỢC(char CỬA_CHỌN[],int *CASH, int *TIỀN_CƯỢC)
{
    printf("---------------\n");
    printf("CASH: %d$\n", *CASH);
    printf("(TAI) * (XIU)\n");
    printf("\n");
    
    while(1)
    {
        printf("ĐẶT VÀO CỬA: ");
        scanf("%s", CỬA_CHỌN);
        printf("TIỀN CƯỢC: ");
        scanf("%d", TIỀN_CƯỢC);

        if(strcmp(CỬA_CHỌN, "TAI") == 0)
        {
            if(*TIỀN_CƯỢC < *CASH)
            {
                printf("CƯỢC %d$ vào TÀI !!!\n", *TIỀN_CƯỢC);
                break;
            }
            else if(*TIỀN_CƯỢC == *CASH)
            {
                printf("TẤT TAY vào TÀI !!!\n", *TIỀN_CƯỢC);
                break;
            }
        }
        else if(strcmp(CỬA_CHỌN, "XIU") == 0)
        {
            if(*TIỀN_CƯỢC < *CASH)
            {
                printf("CƯỢC %d$ vào XỈU !!!\n", *TIỀN_CƯỢC);
                break;
            }
            else if(*TIỀN_CƯỢC == *CASH)
            {
                printf("TẤT TAY vào XỈU !!!\n", *TIỀN_CƯỢC);
                break;
            }
        }
        else
        {
            printf("ĐẶT CƯỢC KHÔNG THÀNH CÔNG !!!\n");
        }
    }
}

int RAN_DICE(void)
{
    int DICE = (rand() % 6) + 1;
    return DICE;
}

int SUM(int DICE1, int DICE2, int DICE3)
{
    int SUM = (DICE1 + DICE2 + DICE3);
    return SUM;
}

void ĐIỀU_KIỆN(char CỬA_VÀO[], int DICE1, int DICE2, int DICE3, int SUM_DICE)
{
    if(DICE1 == DICE2 && DICE2 == DICE3)
    {
        printf("<~ 3 ĐỒNG NHẤT ~>\n");
        strcpy(CỬA_VÀO, "3 DONG NHAT");
    }
    else
    {
        if(SUM_DICE >= 4 && SUM_DICE <= 10)
        {
            printf("<~ XỈU ~>\n");
            strcpy(CỬA_VÀO, "XIU");
        }
        else
        {
            printf("<~ TÀI ~>\n");
            strcpy(CỬA_VÀO, "TAI");
        }
    }
}

void KẾT_LUẬN(char CỬA_CHỌN[], char CỬA_VÀO[], int *CASH, int *TIỀN_CƯỢC)
{
    if(strcmp(CỬA_CHỌN, CỬA_VÀO) == 0)
    {
        printf("+%d$  BÚ!!!\n", *TIỀN_CƯỢC);
        *CASH = *CASH + *TIỀN_CƯỢC;

    }
    // else if(strcmp(CỬA_VÀO, "3 DONG NHAT") == 0)
    // {
    //     printf("+%d$  BÚ!!!\n", (*TIỀN_CƯỢC *5));
    //     *CASH = *CASH + (*TIỀN_CƯỢC *5);
    // }
    else
    {
        printf("-%d$  ĐEN!!!\n", *TIỀN_CƯỢC);
        *CASH = *CASH - *TIỀN_CƯỢC;
    }
}

void PRINT_DICE(int DICE1, int DICE2, int DICE3)
{
    sleep(1);
    printf("  [%d]\n", DICE1);
    sleep(3);
    printf("[%d] ", DICE2);
    sleep(3);
    printf("[%d]", DICE3);
    sleep(1);
}
