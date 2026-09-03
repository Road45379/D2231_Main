/*
 * UART_User_Code.c
 *
 *串口用户层代码
 *
 *  Created on: 2025-12-22
 *      Author: Administrator
 */
#include "Gloable_Schema.h"
#include "Set_Time.h"
typedef struct
{
	int Addr;
	int IRQ;
}UART_NUM_TO_ADDR;
static  UART_NUM_TO_ADDR _UART_NUM_TO_ADDR[] =
{
		{0x43C00000,61},
		{0x43C10000,62},
		{0x43C20000,63},
		{0x43C30000,64},
		{0x43C40000,65},
		{0x43CB0000,66}
};


static queue *PQueue_RecvUART1 = NULL;//串口接收队列
static queue *PQueue_RecvUART2 = NULL;//串口接收队列
static queue *PQueue_RecvUART3 = NULL;//串口接收队列
static queue *PQueue_RecvUART4 = NULL;//串口接收队列
static int recvUart1_n = 0;
static char recvUart1_cmdtmp[4096];
void DataComUART1(unsigned char Dat, int id)
{
	if(Dat == '>')
	{
		recvUart1_n = 0;
		memset(recvUart1_cmdtmp, 0, 4096);
	}
	recvUart1_cmdtmp[recvUart1_n++] = Dat;
	if(Dat == 0x0A && recvUart1_cmdtmp[recvUart1_n - 2] == 0x0D)
	{
		if(recvUart1_cmdtmp[0] != '>')
		{
			return;
		}
		if(PackByte(recvUart1_cmdtmp + 1) == 0x03)
		{
			//printf("uart1 recv : %s\n", recvUart1_cmdtmp);
		}

		char buf[32] = {0};
		get_format_time_ms(buf);
		//printf("%s uart1 recv : %s\n", buf, recvUart1_cmdtmp);
		//数据存入接收队列
		if(strlen(recvUart1_cmdtmp) < 4096)
		{
			enQueue(PQueue_RecvUART1, recvUart1_cmdtmp, strlen(recvUart1_cmdtmp));
		}
		recvUart1_n = 0;
		memset(recvUart1_cmdtmp, 0, sizeof(recvUart1_cmdtmp));
	}
	//printf("%c", Dat);
}


static int recvUart2_n = 0;
static char recvUart2_cmdtmp[4096];
void DataComUART2(unsigned char Dat, int id)
{
	if(Dat == '>')
	{
		recvUart2_n = 0;
	}
	recvUart2_cmdtmp[recvUart2_n++] = Dat;
	if(Dat == 0x0A || recvUart2_cmdtmp[recvUart2_n - 2] == 0x0D)
	{
		if(recvUart2_cmdtmp[0] != '>')
		{
			return;
		}
		printf("uart2 recv : %s\n", recvUart2_cmdtmp);
		//数据存入接收队列
		if(strlen(recvUart2_cmdtmp) < 4096)
		{
			//printf("recv : %s", recvUart2_cmdtmp);
			enQueue(PQueue_RecvUART2, recvUart2_cmdtmp, strlen(recvUart2_cmdtmp));
		}
		recvUart2_n = 0;
		memset(recvUart2_cmdtmp, 0, sizeof(recvUart2_cmdtmp));
	}
	//printf("%c", Dat);
}

static int recvUart3_n = 0;
static char recvUart3_cmdtmp[4096];
void DataComUART3(unsigned char Dat, int id)
{
	if(Dat == '>')
	{
		recvUart3_n = 0;
	}
	recvUart3_cmdtmp[recvUart3_n++] = Dat;
	if(Dat == 0x0A || recvUart3_cmdtmp[recvUart3_n - 2] == 0x0D)
	{
		if(recvUart3_cmdtmp[0] != '>')
		{
			return;
		}
		printf("uart3 recv : %s\n", recvUart3_cmdtmp);
		//数据存入接收队列
		if(strlen(recvUart3_cmdtmp) < 4096)
		{
			//printf("recv : %s", recvUart3_cmdtmp);
			enQueue(PQueue_RecvUART3, recvUart3_cmdtmp, strlen(recvUart3_cmdtmp));
		}
		recvUart3_n = 0;
		memset(recvUart3_cmdtmp, 0, sizeof(recvUart3_cmdtmp));
	}
	//printf("%c", Dat);
}

static int recvUart4_n = 0;
static char recvUart4_cmdtmp[4096];
void DataComUART4(unsigned char Dat, int id)
{
	if(Dat == '>')
	{
		recvUart4_n = 0;
	}
	recvUart4_cmdtmp[recvUart4_n++] = Dat;
	if(Dat == 0x0A || recvUart4_cmdtmp[recvUart4_n - 2] == 0x0D)
	{
		if(recvUart4_cmdtmp[0] != '>')
		{
			return;
		}
		//printf("uart4 recv : %s\n", recvUart4_cmdtmp);
		//数据存入接收队列
		if(strlen(recvUart4_cmdtmp) < 4096)
		{
			enQueue(PQueue_RecvUART4, recvUart4_cmdtmp, strlen(recvUart4_cmdtmp));
		}

		recvUart4_n = 0;
		memset(recvUart4_cmdtmp, 0, sizeof(recvUart4_cmdtmp));
	}
	//printf("%c", Dat);
}


void myinitQueue()
{
	PQueue_RecvUART1 = (queue *) malloc(sizeof(queue));//队列申请内存
	PQueue_RecvUART2 = (queue *) malloc(sizeof(queue));
	PQueue_RecvUART3 = (queue *) malloc(sizeof(queue));//队列申请内存
	PQueue_RecvUART4 = (queue *) malloc(sizeof(queue));//队列申请内存

	PQueue_TarskControlModule1 = (queue *) malloc(sizeof(queue));//队列申请内存
	PQueue_ManipulatorModule1 = (queue *) malloc(sizeof(queue));//队列申请内存
	PQueue_ETH_Send = (queue *) malloc(sizeof(queue));//队列申请内存
	PQueue_TurnPlate_1_Module = (queue *) malloc(sizeof(queue));//队列申请内存
	PQueue_TurnPlate_2_Module = (queue *) malloc(sizeof(queue));//队列申请内存
	PQueue_TurnPlate_3_Module = (queue *) malloc(sizeof(queue));//队列申请内存
	PQueue_SampleShelf_Module = (queue *) malloc(sizeof(queue));//队列申请内存
	PQueue_ControlBoard_1_Module = (queue *) malloc(sizeof(queue));//队列申请内存
	PQueue_ControlBoard_2_Module = (queue *) malloc(sizeof(queue));//队列申请内存
	PQueue_ControlBoard_3_Module = (queue *) malloc(sizeof(queue));//队列申请内存
	PQueue_ControlBoard_4_Module = (queue *) malloc(sizeof(queue));//队列申请内存

	initQueue(PQueue_RecvUART1);
	initQueue(PQueue_RecvUART2);
	initQueue(PQueue_RecvUART3);
	initQueue(PQueue_RecvUART4);
	initQueue(PQueue_TarskControlModule1);
	initQueue(PQueue_ManipulatorModule1);
	initQueue(PQueue_ETH_Send);
	initQueue(PQueue_TurnPlate_1_Module);
	initQueue(PQueue_TurnPlate_2_Module);
	initQueue(PQueue_TurnPlate_3_Module);
	initQueue(PQueue_SampleShelf_Module);
	initQueue(PQueue_ControlBoard_1_Module);
	initQueue(PQueue_ControlBoard_2_Module);
	initQueue(PQueue_ControlBoard_3_Module);
	initQueue(PQueue_ControlBoard_4_Module);
}


void (*DataComUART[4])(unsigned char Dat, int id) ={DataComUART1,DataComUART2,DataComUART3,DataComUART4};

pthread_mutex_t Uart_1_Send_mut;
pthread_mutex_t Uart_2_Send_mut;
pthread_mutex_t Uart_3_Send_mut;
pthread_mutex_t Uart_4_Send_mut;

pthread_mutex_t Uart_Send_mut[4];

void Uart_Open()
{
	myinitQueue();

	pthread_mutex_init(&Uart_Send_mut[0],NULL);
	pthread_mutex_init(&Uart_Send_mut[1],NULL);
	pthread_mutex_init(&Uart_Send_mut[2],NULL);
	pthread_mutex_init(&Uart_Send_mut[3],NULL);

	int i = 0;
	for(; i < 4; i++)
	{
		Set_fd_RS485_115200(i, Uart16550_Open(_UART_NUM_TO_ADDR[UART3+i].Addr, _UART_NUM_TO_ADDR[UART3+i].IRQ ,115200, stopBits_1, Parity_None, 0, 0, DataComUART[i], 0));
	}

}

/*
 * 串口发送函数
 * 成功返回发送的长度，失败返回 地址<< 8 && 命令号
 */
int UartSend(int Module_Add, int Motor_Add, char cmd_add, int num, ...)
{
	va_list args;
	char send_crcbuf[8] = "";
	char sndbuf[1024];
	memset(sndbuf, '\0', sizeof(sndbuf));
	sprintf(sndbuf, "%c%02X%c", Cmd_Hand, Motor_Add, cmd_add);
	va_start(args, num);
	while(num-- > 0)
	{
		strcat(sndbuf, va_arg(args, char*));
	}
	va_end(args);
	crc_check_8005((uint8_t *)sndbuf, send_crcbuf);
	strcat(sndbuf, send_crcbuf);
	strcat(sndbuf, "\r\n");
	struct timeval Time_UART_Send;
	struct timeval Time_UART_Now;
	int sendlen = 0;
	int index = 0;
	//bool i = false;
	pthread_mutex_lock(&Uart_Send_mut[Module_Add]);
	for(index = 0; index < 3; index++)
	{
		if(index == 1)
		{
			int point = 1;
		}
		gettimeofday(&Time_UART_Send, NULL);//获取发送时间
		if((Module_Add == fd_RS485_index_0 && AsciiToHex(cmd_add) == 0x0E) //电磁铁板查状态指令
				|| (Module_Add == fd_RS485_index_0 && AsciiToHex(cmd_add) == 0))//分控状态查询指令
		{
			//printf("index = %d  send : %s", index, sndbuf);
		}
		else
		{
			char buf[32] = {0};
			get_format_time_ms(buf);
			printf("%s index = %d  send : %s", buf, index, sndbuf);
		}

		if(Module_Add == fd_RS485_index_0)//电磁铁板
		{
			_ControlBoard[Module_Add].Motor[Motor_Add].Send_OK[AsciiToHex(cmd_add)] = false;
		}else
		{
			_ControlBoard[Module_Add].Motor[Motor_Add].Send_OK[(int)(cmd_add - 'A')] = false;
		}

		sendlen = Uart16550_Send(Get_fd_RS485_115200(Module_Add), (uint8_t*)sndbuf, strlen(sndbuf));
		while(1)
		{
			gettimeofday(&Time_UART_Now, NULL);//获取当前时间
			if(Module_Add == fd_RS485_index_0)//电磁铁板
			{
				if(_ControlBoard[Module_Add].Motor[Motor_Add].Send_OK[AsciiToHex(cmd_add)] == true)
				{
					_ControlBoard[Module_Add].Motor[Motor_Add].Send_OK[AsciiToHex(cmd_add)] = false;
					pthread_mutex_unlock(&Uart_Send_mut[Module_Add]);
					return 0;
				}
			}else
			{
				if(_ControlBoard[Module_Add].Motor[Motor_Add].Send_OK[(int)(cmd_add - 'A')] == true)
				{
					_ControlBoard[Module_Add].Motor[Motor_Add].Send_OK[(int)(cmd_add - 'A')] = false;
					pthread_mutex_unlock(&Uart_Send_mut[Module_Add]);
					return 0;
				}
			}

			if((1000000 * (Time_UART_Now.tv_sec - Time_UART_Send.tv_sec) + Time_UART_Now.tv_usec - Time_UART_Send.tv_usec) > 1000000)
			{
				break;
			}
			usleep(10000);
		}
	}
	pthread_mutex_unlock(&Uart_Send_mut[Module_Add]);
	return -1;
}

/*
 * 读电机版本返回
 */
void MOTOR_COM_READ_VERSION_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	memset(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, 0, sizeof(_ControlBoard[fd_RS485_index_3].Motor[_recv_mgstrt_8005->motoraddr].point));
	sprintf(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, "%02X",  _recv_mgstrt_8005->DLC);
	memcpy(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point + 2, _recv_mgstrt_8005->Data_H, _recv_mgstrt_8005->DLC);
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[(int)(_recv_mgstrt_8005->cmdnum - 'A')] = true;
}


/*
 * 力矩模式返回
 */
void MOTOR_MOMENT_MODE_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	memset(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, 0, sizeof(_ControlBoard[fd_RS485_index_3].Motor[_recv_mgstrt_8005->motoraddr].point));
	memcpy(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, _recv_mgstrt_8005->Data_H, 14);
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[(int)(_recv_mgstrt_8005->cmdnum - 'A')] = true;
}

/*
 * 解锁/锁定电机返回
 */
void MOTOR_FREE_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	memset(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, 0, sizeof(_ControlBoard[fd_RS485_index_3].Motor[_recv_mgstrt_8005->motoraddr].point));
	memcpy(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, _recv_mgstrt_8005->Data_H, 14);
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[(int)(_recv_mgstrt_8005->cmdnum - 'A')] = true;
}

/*
 * 读取电机坐标返回
 */
void MOTOR_READSTEPS_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	memset(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, 0, sizeof(_ControlBoard[fd_RS485_index_3].Motor[_recv_mgstrt_8005->motoraddr].point));
	memcpy(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, _recv_mgstrt_8005->Data_H, 8);
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[(int)(_recv_mgstrt_8005->cmdnum - 'A')] = true;
}

/*
 * 复位返回
 */
void MOTOR_COM_RESET_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	memset(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, 0, sizeof(_ControlBoard[fd_RS485_index_3].Motor[_recv_mgstrt_8005->motoraddr].point));
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[(int)(_recv_mgstrt_8005->cmdnum - 'A')] = true;
}

/*
 * 读复位状态返回
 */
void MOTOR_COM_READRESETSTATE_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	memset(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, 0, sizeof(_ControlBoard[fd_RS485_index_3].Motor[_recv_mgstrt_8005->motoraddr].point));
	memcpy(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, _recv_mgstrt_8005->Data_H, 2);
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[(int)(_recv_mgstrt_8005->cmdnum - 'A')] = true;
}

/*
 * 设置电机位置返回
 */
void MOTOR_COM_SETSTEPS_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	memset(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, 0, sizeof(_ControlBoard[fd_RS485_index_3].Motor[_recv_mgstrt_8005->motoraddr].point));
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[(int)(_recv_mgstrt_8005->cmdnum - 'A')] = true;
}

/*
 * 查询电机是否到位
 */
void MOTOR_COM_READ_IN_PLACE_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	memset(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, 0, sizeof(_ControlBoard[fd_RS485_index_3].Motor[_recv_mgstrt_8005->motoraddr].point));
	memcpy(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, _recv_mgstrt_8005->Data_H, 2);
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[(int)(_recv_mgstrt_8005->cmdnum - 'A')] = true;
}

/*
 * 读RFID返回
 */
void READ_RFID_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	memset(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, 0, sizeof(_ControlBoard[fd_RS485_index_3].Motor[_recv_mgstrt_8005->motoraddr].point));
	memcpy(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, _recv_mgstrt_8005->Data_H, 108);
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].State[(int)(_recv_mgstrt_8005->cmdnum - 'A')] = PackByte(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point);
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[(int)(_recv_mgstrt_8005->cmdnum - 'A')] = true;
}

/*
 * 写RFID返回
 */
void WRITE_RFID_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	memset(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, 0, sizeof(_ControlBoard[fd_RS485_index_3].Motor[_recv_mgstrt_8005->motoraddr].point));
	memcpy(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, _recv_mgstrt_8005->Data_H, 96);
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].State[(int)(_recv_mgstrt_8005->cmdnum - 'A')] = PackByte(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point);
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[(int)(_recv_mgstrt_8005->cmdnum - 'A')] = true;
}

/*
 * 读电机参数返回
 */
void MOTOR_COM_READ_PARA_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	memset(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, 0, sizeof(_ControlBoard[fd_RS485_index_3].Motor[_recv_mgstrt_8005->motoraddr].point));
	sprintf(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, "%02X",  _recv_mgstrt_8005->DLC);
	memcpy(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point + 2, _recv_mgstrt_8005->Data_H, _recv_mgstrt_8005->DLC);
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[(int)(_recv_mgstrt_8005->cmdnum - 'A')] = true;
}

/*
 * 写电机参数返回
 */
void MOTOR_COM_WRITE_PARA_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[(int)(_recv_mgstrt_8005->cmdnum - 'A')] = true;
}

/*
 * 保存电机参数返回
 */
void MOTOR_COM_SAVE_PARA_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[(int)(_recv_mgstrt_8005->cmdnum - 'A')] = true;
}

/*
 * 读电机状态返回
 */
void MOTOR_COM_READ_STATE_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	memset(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, 0, sizeof(_ControlBoard[fd_RS485_index_3].Motor[_recv_mgstrt_8005->motoraddr].point));
	memcpy(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, _recv_mgstrt_8005->Data_H, _recv_mgstrt_8005->DLC);
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[(int)(_recv_mgstrt_8005->cmdnum - 'A')] = true;
}


void RS458_4_BoardRecv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	switch(_recv_mgstrt_8005->cmdnum){
	case MOTOR_COM_READ_VERSION:
		MOTOR_COM_READ_VERSION_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_MOMENT_MODE:
		MOTOR_MOMENT_MODE_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_FREE://解锁/锁定电机
		MOTOR_FREE_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_READSTEPS://读取电机坐标
		MOTOR_READSTEPS_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_RESET://电爪复位返回
		MOTOR_COM_RESET_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_READRESETSTATE://读电爪复位状态
		MOTOR_COM_READRESETSTATE_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_SETSTEPS://设置电机位置返回
		MOTOR_COM_SETSTEPS_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_READ_IN_PLACE://查询电机是否到位
	{
		MOTOR_COM_READ_IN_PLACE_8005_Recv(_recv_mgstrt_8005);
		MOTOR_COM_READ_STATE_8005_Recv(_recv_mgstrt_8005);
	}
		break;
	case READ_RFID://读RFID
		READ_RFID_8005_Recv(_recv_mgstrt_8005);
		break;
	case WRITE_RFID://写RFID
		WRITE_RFID_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_READ_PARA://读电机参数
		MOTOR_COM_READ_PARA_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_WRITE_PARA://读电机参数
		MOTOR_COM_WRITE_PARA_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_SAVE_PARA://读电机参数
		MOTOR_COM_SAVE_PARA_8005_Recv(_recv_mgstrt_8005);
		break;
	}
}

void RS458_3_BoardRecv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	switch(_recv_mgstrt_8005->cmdnum){
	case MOTOR_COM_READ_VERSION:
		MOTOR_COM_READ_VERSION_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_MOMENT_MODE:
		MOTOR_MOMENT_MODE_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_FREE://解锁/锁定电机
		MOTOR_FREE_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_READSTEPS://读取电机坐标
		MOTOR_READSTEPS_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_RESET://电爪复位返回
		MOTOR_COM_RESET_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_READRESETSTATE://读电爪复位状态
		MOTOR_COM_READRESETSTATE_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_SETSTEPS://设置电机位置返回
		MOTOR_COM_SETSTEPS_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_READ_IN_PLACE://查询电机是否到位
		MOTOR_COM_READ_IN_PLACE_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_READ_PARA://读电机参数
		MOTOR_COM_READ_PARA_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_WRITE_PARA://读电机参数
		MOTOR_COM_WRITE_PARA_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_SAVE_PARA://读电机参数
		MOTOR_COM_SAVE_PARA_8005_Recv(_recv_mgstrt_8005);
		break;
	}
}

/*
 * 电机启停返回
 */
void MOTOR_COM_MOTOR_START_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[(int)(_recv_mgstrt_8005->cmdnum - 'A')] = true;
}


void RS458_2_BoardRecv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	switch(_recv_mgstrt_8005->cmdnum){
	case MOTOR_COM_READ_VERSION:
		MOTOR_COM_READ_VERSION_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_MOMENT_MODE:
		MOTOR_MOMENT_MODE_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_FREE://解锁/锁定电机
		MOTOR_FREE_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_READSTEPS://读取电机坐标
		MOTOR_READSTEPS_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_RESET://电爪复位返回
		MOTOR_COM_RESET_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_READRESETSTATE://读电爪复位状态
		MOTOR_COM_READRESETSTATE_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_SETSTEPS://设置电机位置返回
		MOTOR_COM_SETSTEPS_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_READ_IN_PLACE://查询电机是否到位
		MOTOR_COM_READ_IN_PLACE_8005_Recv(_recv_mgstrt_8005);
		break;
	case READ_RFID://读RFID
		READ_RFID_8005_Recv(_recv_mgstrt_8005);
		break;
	case WRITE_RFID://写RFID
		WRITE_RFID_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_MOTOR_START:
		MOTOR_COM_MOTOR_START_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_READ_PARA://读电机参数
		MOTOR_COM_READ_PARA_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_WRITE_PARA://读电机参数
		MOTOR_COM_WRITE_PARA_8005_Recv(_recv_mgstrt_8005);
		break;
	case MOTOR_COM_SAVE_PARA://读电机参数
		MOTOR_COM_SAVE_PARA_8005_Recv(_recv_mgstrt_8005);
		break;
	}
}

recv_mgstrt_8005 _recv_mgstrt_8005;
void Recv_UartToCom(char *buff, int Moudle_Add)
{
	char cmd_buf[16] = "";
	int len = strlen(buff);
	memset(cmd_buf, 0, sizeof(cmd_buf));
	memset(&_recv_mgstrt_8005, 0, sizeof(recv_mgstrt_8005));
	_recv_mgstrt_8005.srcaddr = Moudle_Add;
	_recv_mgstrt_8005.motoraddr = PackByte(buff + 1);//电机地址
	_recv_mgstrt_8005.cmdnum = buff[3];//功能码

	_recv_mgstrt_8005.DLC = len - 4 - 6;//减去头（4）和CRC（4）和尾（2）
	if(_recv_mgstrt_8005.DLC > 0)
	{
		memcpy(_recv_mgstrt_8005.Data_H, buff + 4, _recv_mgstrt_8005.DLC);//数据
	}
}


/*
 * 接收解析
 * 返回: 1:队列为空, 2:出队失败, 0:解析成功,
 */
int RecvAnalysis(queue *_queue, int Moudle_Add, void (*ControlBoardRecv)(recv_mgstrt_8005*))
{
	char Recv_queue_buf[1024] = "";
	int ret = 0;
	if(isEmpityQueue(_queue) == 3)
	{
		memset(Recv_queue_buf, 0, sizeof(Recv_queue_buf));
		ret = deQueue(_queue, Recv_queue_buf);
		if(ret == 2)
		{
			if(CompareCRC_8005(Recv_queue_buf) == 0)
			{
				Recv_UartToCom(Recv_queue_buf, Moudle_Add);
				ControlBoardRecv(&_recv_mgstrt_8005);
				return 0;
			}
		}else{
			return 2;
		}
	}else
	{
		return 1;
	}
	return -1;
}

/*
 * 读电磁铁版本返回
 */
void MAGENT_COM_READ_VERSION_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	memset(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, 0, sizeof(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point));
	memcpy(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, _recv_mgstrt_8005->Data_H, _recv_mgstrt_8005->DLC);
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[AsciiToHex(_recv_mgstrt_8005->cmdnum)] = true;
}


/*
 * 查询电磁铁板状态返回
 */
void MAGENT_COM_READSTEPS_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	memset(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, 0, sizeof(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point));
	memcpy(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, _recv_mgstrt_8005->Data_H, 17);
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[AsciiToHex(_recv_mgstrt_8005->cmdnum)] = true;
}

/*
 * LED状态控制返回
 */
void MAGENT_COM_LED_CONTROL_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[AsciiToHex(_recv_mgstrt_8005->cmdnum)] = true;
}

/*
 * 查询分控状态返回
 */
void Get_State_Command_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	memset(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, 0, sizeof(_ControlBoard[fd_RS485_index_3].Motor[_recv_mgstrt_8005->motoraddr].point));
	memcpy(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, _recv_mgstrt_8005->Data_H, 7);
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[AsciiToHex(_recv_mgstrt_8005->cmdnum)] = true;
}

/*
 * 分控设置坐标返回
 */
void ControlBoard_Set_Motor_Place_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	memset(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, 0, sizeof(_ControlBoard[fd_RS485_index_3].Motor[_recv_mgstrt_8005->motoraddr].point));
	memcpy(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, _recv_mgstrt_8005->Data_H, 12);
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[AsciiToHex(_recv_mgstrt_8005->cmdnum)] = true;
}

/*
 * 分控解锁电机返回
 */
void ControlBoard_FreeMortor_Command_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[AsciiToHex(_recv_mgstrt_8005->cmdnum)] = true;
}

/*
 * 分控设置整机模式返回
 */
void ControlBoard_Set_Mode_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[AsciiToHex(_recv_mgstrt_8005->cmdnum)] = true;
}

/*
 * 分控分支释放返回
 */
void ControlBoard_Branch_Free_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[AsciiToHex(_recv_mgstrt_8005->cmdnum)] = true;
}

/*
 * 分控电机复位返回
 */
void ControlBoard_Motor_Reset_Command_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[AsciiToHex(_recv_mgstrt_8005->cmdnum)] = true;
}


/*
 * 分控读写参数返回
 */
void ControlBoard_ReadOrWrite_Para_Command_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	memset(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, 0, sizeof(_ControlBoard[fd_RS485_index_3].Motor[_recv_mgstrt_8005->motoraddr].point));
	memcpy(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, _recv_mgstrt_8005->Data_H, 128);
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[AsciiToHex(_recv_mgstrt_8005->cmdnum)] = true;
}

/*
 * 分控读版本返回
 */
void ControlBoard_Read_Version_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	memset(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, 0, sizeof(_ControlBoard[fd_RS485_index_3].Motor[_recv_mgstrt_8005->motoraddr].point));
	memcpy(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, _recv_mgstrt_8005->Data_H, _recv_mgstrt_8005->DLC);
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[AsciiToHex(_recv_mgstrt_8005->cmdnum)] = true;
}

/*
 * 分控92可测试项目配置
 */
void ControlBoard_92_Can_Test_Project_Command_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	memset(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, 0, sizeof(_ControlBoard[fd_RS485_index_3].Motor[_recv_mgstrt_8005->motoraddr].point));
	memcpy(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, _recv_mgstrt_8005->Data_H, _recv_mgstrt_8005->DLC);
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[AsciiToHex(_recv_mgstrt_8005->cmdnum)] = true;
}

/*
 * 转盘是否响应
 */
void ControlBoard_Turntable_Respond_Command_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[AsciiToHex(_recv_mgstrt_8005->cmdnum)] = true;
}


/*
 * 读写电机参数返回
 */
void ControlBoard_Motor_Para_Command_8005_Recv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	memset(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, 0, sizeof(_ControlBoard[fd_RS485_index_3].Motor[_recv_mgstrt_8005->motoraddr].point));
	sprintf(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point, "%02X",  _recv_mgstrt_8005->DLC);
	memcpy(_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].point + 2, _recv_mgstrt_8005->Data_H, _recv_mgstrt_8005->DLC);
	_ControlBoard[_recv_mgstrt_8005->srcaddr].Motor[_recv_mgstrt_8005->motoraddr].Send_OK[AsciiToHex(_recv_mgstrt_8005->cmdnum)] = true;
}


void RS458_1_BoardRecv(recv_mgstrt_8005* _recv_mgstrt_8005)
{
	switch(_recv_mgstrt_8005->cmdnum){
	case MAGENT_COM_READ_VERSION:
		MAGENT_COM_READ_VERSION_8005_Recv(_recv_mgstrt_8005);
		break;
	case MAGENT_COM_READSTEPS:
		MAGENT_COM_READSTEPS_8005_Recv(_recv_mgstrt_8005);
		break;
	case MAGENT_COM_LED_CONTROL:
		MAGENT_COM_LED_CONTROL_8005_Recv(_recv_mgstrt_8005);
		break;
	case ControlBoard_Read_Version_Command:
		ControlBoard_Read_Version_8005_Recv(_recv_mgstrt_8005);
		break;
	case ControlBoard_Get_State_Command:
		Get_State_Command_8005_Recv(_recv_mgstrt_8005);
		break;
	case ControlBoard_Set_Motor_Place_Command:
		ControlBoard_Set_Motor_Place_8005_Recv(_recv_mgstrt_8005);
		break;
	case ControlBoard_FreeMortor_Command:
		ControlBoard_FreeMortor_Command_8005_Recv(_recv_mgstrt_8005);
		break;
	case ControlBoard_Set_Mode_Command:
		ControlBoard_Set_Mode_8005_Recv(_recv_mgstrt_8005);
		break;
	case ControlBoard_Branch_Free_Command:
		ControlBoard_Branch_Free_8005_Recv(_recv_mgstrt_8005);
		break;
	case ControlBoard_Motor_Reset_Command:
		ControlBoard_Motor_Reset_Command_8005_Recv(_recv_mgstrt_8005);
		break;
	case ControlBoard_ReadOrWrite_Para_Command:
		ControlBoard_ReadOrWrite_Para_Command_8005_Recv(_recv_mgstrt_8005);
		break;
	case ControlBoard_92_Can_Test_Project_Command:
		ControlBoard_92_Can_Test_Project_Command_8005_Recv(_recv_mgstrt_8005);
		break;
	case ControlBoard_Turntable_Respond_Command:
		ControlBoard_Turntable_Respond_Command_8005_Recv(_recv_mgstrt_8005);
		break;
	case ControlBoard_Motor_Para_Command:
		ControlBoard_Motor_Para_Command_8005_Recv(_recv_mgstrt_8005);
		break;
	}
}

void *Recv_Uart_thread()
{
	while(1)
	{
		RecvAnalysis(PQueue_RecvUART4, fd_RS485_index_3, RS458_4_BoardRecv);
		RecvAnalysis(PQueue_RecvUART3, fd_RS485_index_2, RS458_3_BoardRecv);
		RecvAnalysis(PQueue_RecvUART2, fd_RS485_index_1, RS458_2_BoardRecv);
		RecvAnalysis(PQueue_RecvUART1, fd_RS485_index_0, RS458_1_BoardRecv);
		usleep(1);
	}
}
