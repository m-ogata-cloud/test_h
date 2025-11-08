#include "Function_Motor.h"
#include "MotorData.h"
#include <Windows.h>
#include <sstream>
#include <iostream>
#include <thread>
#include <string>

int Function_Motor::OpenPortMoterDri(LPCWSTR portname)
{
    // ポートの作成
    moterHandle1 = CreateFile(
        portname,						// ポートの名前： どのポートを開くのか
        GENERIC_READ | GENERIC_WRITE,	// アクセスモード：　通常送受信ともするので読書き両方を指定
        0,								// 共有モード：　通常0に設定　再オープン禁止
        NULL,							// セキュリティアトリビュート：通信では通常NULLに設定　
        OPEN_EXISTING,					// クリエイトﾃﾞｨｽﾄﾘビューション：通常COMポートはすでに存在しているのでOPEN_EXISTINGとします。
        FILE_ATTRIBUTE_NORMAL,			// 属性：通信の場合属性はないのでFILE_ATTRIBUTE_NORMAL（属性なし）を指定　
        NULL							// テンプレートのハンドル：　通信の場合関係ない　通常NULLを指定
    );
    if (moterHandle1 == INVALID_HANDLE_VALUE)  //ハンドル取得に失敗した場合
    {
        DWORD dwLastError = GetLastError();
        std::ostringstream oss;
        oss << "CSerialPort::Open, Failed to open the comms port, Error:" << dwLastError << "\n";
        std::cout << oss.str();
        return -1;
    }

    // 送受信バッファの設定
    Ret = SetupComm(
        moterHandle1,	// 通信デバイスのハンドル：CreateFile()で取得したハンドルを指定
        1024,   // 受信バッファーサイズ：　受信のバッファーサイズをバイト単位で指定
        1024    // 送信バッファーサイズ：　送信のバッファーサイズをバイト単位で指定
    );
    if (Ret == FALSE) {
        DWORD dwLastError = GetLastError();
        std::ostringstream oss;
        oss << "CSerialPort::Open, Failed to open the comms port, Error:" << dwLastError << "\n";
        std::cout << oss.str();
        CloseHandle(moterHandle1);
        return -1;
    }

    // 送受信バッファの初期化
    Ret = PurgeComm(
        moterHandle1,	// 通信デバイスのハンドル：CreateFile()で取得したハンドルを指定
        PURGE_TXABORT | PURGE_RXABORT | PURGE_TXCLEAR | PURGE_RXCLEAR
        // 実行する操作： 上記は未処理の読書きの中止及び送受信のバッファーのクリアを指定
    );
    if (Ret == FALSE) {
        DWORD dwLastError = GetLastError();
        std::ostringstream oss;
        oss << "CSerialPort::Open, Failed to open the comms port, Error:" << dwLastError << "\n";
        std::cout << oss.str();
        CloseHandle(moterHandle1);
        return -1;
    }

    // DCB構造体(通信コンフィグ)の設定


    // データ
    GetCommState(moterHandle1, &dcb);
    dcb.DCBlength = sizeof(DCB);
    dcb.BaudRate = CBR_115200;
    //dcb.BaudRate = 230400;
    dcb.ByteSize = 8;        //  紛らわしいけど、データビットのサイズなので、8ビット
    dcb.Parity = EVENPARITY;
    dcb.StopBits = ONESTOPBIT;

    //ハードウェアフロー制御  
    dcb.fOutxCtsFlow = FALSE;       // 　CTSハードウェアフロー制御：CTS制御を使用しない場合はFLASEを指定
    //   　　　　　　CTS 制御をする場合はTRUEを指定してCTS信号を監視します。                    
    dcb.fOutxDsrFlow = FALSE;       //  DSRハードウェアフロー制御：使用しない場合はFALSEを指定
    dcb.fDtrControl = DTR_CONTROL_DISABLE;    // DTR有効/無効：　無効なら　DTR_CONTROL_DISABLE;ISABLE
    dcb.fRtsControl = RTS_CONTROL_DISABLE;  // RTS制御：　RTS制御をしない場合はRTS_CONTROL_DISABLEを指定
    //　　　　　　　 RTS制御をする場合はRTS_CONTROL_ENABLE　等を指定
// ソフトウェアフロー制御
    dcb.fOutX = FALSE;                 // 送信時XON/OFF制御の有無：　なし→FLALSE 
    dcb.fInX = FALSE;                   // 受信時XON/XOFF制御の有無：なし→FALSE 

    dcb.fTXContinueOnXoff = TRUE;    // 受信バッファー満杯＆XOFF受信後の継続送信可否：送信可→TRUE
    dcb.XonLim = 512;                 // XONが送られるまでに格納できる最小バイト数：
    dcb.XoffLim = 512;                 // XOFFが送られるまでに格納できる最小バイト数：
    dcb.XonChar = 0x11;                 // 送信時XON文字 ( 送信可：ビジィ解除 ) の指定：
    //　一般に、XON文字として11H ( デバイス制御１：DC1 )がよく使われます
    dcb.XoffChar = 0x13;             // XOFF文字（送信不可：ビジー通告）の指定：なし→FALSE
    //　一般に、XOFF文字として13H ( デバイス制御3：DC3 )がよく使われます
//その他
    dcb.fNull = TRUE;                 // NULLバイトの破棄： 破棄する→TRUE
    dcb.fAbortOnError = TRUE;         // エラー時の読み書き操作終了：　終了する→TRUE
    dcb.fErrorChar = FALSE;             // パリティエラー発生時のキャラクタ（ErrorChar）置換：　なし→FLALSE
    dcb.ErrorChar = 0x00;             // パリティエラー発生時の置換キャラクタ
    dcb.EofChar = 0x03;             // データ終了通知キャラクタ　：　一般に0x03(ETX)がよく使われます。
    dcb.EvtChar = 0x02;             // イベント通知キャラクタ ：　一般に0x02(STX)がよく使われます



    Ret = SetCommState(moterHandle1, &dcb);  //SetCommState()関数にポートハンドルおよびdcb構造体のアドレスを代入する
    if (Ret == FALSE) {
        DWORD dwLastError = GetLastError();
        std::ostringstream oss;
        oss << "CSerialPort::Open, Failed to open the comms port, Error:" << dwLastError << "\n";
        std::cout << oss.str();
        CloseHandle(moterHandle1);
        return -1;
    }

    // タイムアウトの設定
    COMMTIMEOUTS TimeOut;
    GetCommTimeouts(moterHandle1, &TimeOut);
    TimeOut.ReadIntervalTimeout = MAXDWORD; // 連続するバイト間の最大読み取り間隔
    TimeOut.ReadTotalTimeoutMultiplier = 0;		// 読み取り操作のバイトごとのタイムアウト
    TimeOut.ReadTotalTimeoutConstant = 0;	// 読み取り操作の追加の一定タイムアウト
    TimeOut.WriteTotalTimeoutMultiplier = 10;	// 書き込み操作のバイトごとのタイムアウト
    TimeOut.WriteTotalTimeoutConstant = 200;	// 書き込み操作の追加の一定タイムアウト

    Ret = SetCommTimeouts(moterHandle1, &TimeOut);
    if (Ret == FALSE) {
        DWORD dwLastError = GetLastError();
        std::ostringstream oss;
        oss << "CSerialPort::Open, Failed to open the comms port, Error:" << dwLastError << "\n";
        std::cout << oss.str();
        CloseHandle(moterHandle1);
        return -1;
    }
    else {
        return 1;
    }
}


int Function_Motor::Open_num(int portNum)
{
    std::wstring portName = L"\\\\.\\COM" + std::to_wstring(portNum);
    if (OpenPortMoterDri(portName.c_str()) == 1) {
        return 1;
    }
    else {
        return -1;
    }
}

int Function_Motor::Moter_init()
{
    DWORD writeSize;
    Ret = WriteFile(moterHandle1, startoff, 8, &writeSize, NULL);
    if (!Ret) {
        return -1;
    }
    //SetLastError(0);

    /*
    MessageBox(hwndE, L"1", TEXT("エラー"), MB_OK);
    calcBcc(ex1, 17);
    ret = WriteFile(moterHandle1, ex1, sizeof(ex1), &writeSize, NULL);
    MessageBox(hwndE, L"ex1owari", TEXT("エラー"), MB_OK);
    */


    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, TO_1, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, TO_2, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, TO_3, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, TO_4, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, TO_5, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, TO_6, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, TO_7, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, TO_8, 29, &writeSize, NULL);

    /*  std::this_thread::sleep_for(std::chrono::milliseconds(10));
      Ret = WriteFile(moterHandle1, realTO_0, 29, &writeSize, NULL);

      std::this_thread::sleep_for(std::chrono::milliseconds(10));
      Ret = WriteFile(moterHandle1, realTO_1, 29, &writeSize, NULL);

      std::this_thread::sleep_for(std::chrono::milliseconds(10));
      Ret = WriteFile(moterHandle1, realTO_2, 29, &writeSize, NULL);

      std::this_thread::sleep_for(std::chrono::milliseconds(10));
      Ret = WriteFile(moterHandle1, realTO_3, 29, &writeSize, NULL);

      std::this_thread::sleep_for(std::chrono::milliseconds(10));
      Ret = WriteFile(moterHandle1, realTO_4, 29, &writeSize, NULL);

      std::this_thread::sleep_for(std::chrono::milliseconds(10));
      Ret = WriteFile(moterHandle1, realTO_5, 29, &writeSize, NULL);

      std::this_thread::sleep_for(std::chrono::milliseconds(10));
      Ret = WriteFile(moterHandle1, realTO_6, 29, &writeSize, NULL);

      std::this_thread::sleep_for(std::chrono::milliseconds(10));
      Ret = WriteFile(moterHandle1, realTO_7, 29, &writeSize, NULL);

      std::this_thread::sleep_for(std::chrono::milliseconds(10));
      Ret = WriteFile(moterHandle1, realTO_8, 29, &writeSize, NULL);*/




      //1step18°
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, move_data_1, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, move_data_2, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, move_data_3, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, move_data_4, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, move_data_5, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, move_data_6, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, move_data_7, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, move_data_8, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, move_data_9, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, move_data_10, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, move_data_11, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, move_data_12, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, move_data_13, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, move_data_14, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, move_data_15, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, move_data_16, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, move_data_17, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, move_data_18, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, move_data_19, 29, &writeSize, NULL);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, move_data_20, 29, &writeSize, NULL);


    //テスト
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    Ret = WriteFile(moterHandle1, move_data_T1O1, 29, &writeSize, NULL);



    return 1;
}

int Function_Motor::ClosePort()
{
    if (moterHandle1 != NULL) {
        CloseHandle(moterHandle1);
        moterHandle1 = NULL;
        return 1;
    }
    return -1;
}

int Function_Motor::moter_move(unsigned char data[])
{
    DWORD writeSize;

    //std::this_thread::sleep_for(std::chrono::milliseconds(10));
    BOOL ret = WriteFile(moterHandle1, data, sizeof(data), &writeSize, NULL);
    if (!ret) {
        return -1;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(30));
    ret = WriteFile(moterHandle1, startoff, 8, &writeSize, NULL);
    if (!ret) {
        //DWORD error = GetLastError();
        //TCHAR errorMessage[256];
        //FormatMessage(FORMAT_MESSAGE_FROM_SYSTEM, NULL, error, 0, errorMessage, 256, NULL);
        //MessageBox(hwndE, errorMessage, TEXT("ppp"), MB_OK);
        return -1;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(30));

};

int Function_Motor::start_off()
{
    std::this_thread::sleep_for(std::chrono::milliseconds(30));
    DWORD writeSize;
    BOOL ret = WriteFile(moterHandle1, startoff, 8, &writeSize, NULL);
    return 1;
}

int Function_Motor::motorTO_zhome()
{
    DWORD writeSize;
    BOOL ret = WriteFile(moterHandle1, ZHOMEON, 8, &writeSize, NULL);
    if (!ret) {
        return -1;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(30));
    ret = WriteFile(moterHandle1, ZHOMEOFF, 8, &writeSize, NULL);
    if (!ret) {
        return -1;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(30));

    return 1;
}


int Function_Motor::motor_stop() {
    std::this_thread::sleep_for(std::chrono::milliseconds(30));
    DWORD writeSize;
    BOOL ret = WriteFile(moterHandle1, startoff, 8, &writeSize, NULL);
    return 1;
}