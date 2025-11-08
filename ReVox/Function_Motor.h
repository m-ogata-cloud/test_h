#pragma once
#include<Windows.h>
#include<string>


class Function_Motor
{
public:
	HANDLE moterHandle1;
	DCB dcb;
	BOOL Ret;


	int OpenPortMoterDri(LPCWSTR portname);
	int Open_num(int portNum);

	int Moter_init();

	int ClosePort();

	int moter_move(unsigned char data[]);
	int start_off();
	int motorTO_zhome();

	int motor_stop();

};