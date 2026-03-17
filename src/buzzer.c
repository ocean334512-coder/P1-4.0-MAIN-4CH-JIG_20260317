#include "buzzer.h"
#include "timer.h"


const uint16_t BuzzerScale[8][12] = {{61156,	57724,	54484,	51426,	48540,	45815,	43244,	40817,	38526,	36364,	34323,	32396},
									{30578,		28862,	27242,	25713,	24270,	22908,	21622,	20408,	19263,	18182,	17161,	16198},
									{15289,		14431,	13621,	12856,	12135,	11454,	10811,	10204,	9631,	9091,	8581,	8099},
									{7645,		7215,	6810,	6428,	6067,	5727,	5405,	5102,	4816,	4545,	4290,	4050},
									{3822,		3608,	3405,	3214,	3034,	2863,	2703,	2551,	2408,	2273,	2145,	2025},
									{1911,		1804,	1703,	1607,	1517,	1432,	1351,	1276,	1204,	1136,	1073,	1012},
									{956,		902,	851,	804,	758,	716,	676,	638,	602,	568,	536,	506},
									{478,		451,	426,	402,	379,	358,	338,	319,	301,	284,	268,	253}};

void Buzzer_On(uint8_t octave, uint8_t scale)
{
	CTL_BUZ_PWM = BuzzerScale[octave][scale];
	OCR1C = BuzzerScale[octave][scale] / 2;
	Mcu_Timer_Int_Enable(TIMER1);
	TCNT1 = 0xFFFF - BuzzerScale[octave][scale];
}


void Buzzer_Off(void)
{
	Mcu_Timer_Int_Disable(TIMER1);
}

void Buzzer_Power_On_Alternate(void)
{
	// 6옥타브에서 다른 음계들로 시작음을 생성
	Buzzer_On(OCTAVE_6, SCALE_DO);    // DO
	_delay_ms(100);                   // 100ms 유지
	
	Buzzer_On(OCTAVE_6, SCALE_MI);    // MI
	_delay_ms(100);                   // 100ms 유지
	
	Buzzer_On(OCTAVE_6, SCALE_SOL);   // SOL
	_delay_ms(150);                   // 150ms 유지
	
	Buzzer_On(OCTAVE_6, SCALE_DO);    // DO
	_delay_ms(100);                   // 100ms 유지
	
	Buzzer_On(OCTAVE_6, SCALE_MI);    // MI
	_delay_ms(100);                   // 100ms 유지
	
	Buzzer_On(OCTAVE_6, SCALE_SI);    // SI
	_delay_ms(150);                   // 150ms 유지
	
	Buzzer_Off();                     // 부저 끄기
}


void Buzzer_Power_On(void)
{
	Buzzer_On(OCTAVE_6, SCALE_SOL);
	_delay_ms(150);
	Buzzer_On(OCTAVE_6, SCALE_RE);
	_delay_ms(150);
	Buzzer_On(OCTAVE_6, SCALE_SI);
	_delay_ms(150);
	Buzzer_On(OCTAVE_6, SCALE_SOL);
	_delay_ms(150);
	Buzzer_Off();
}


void Buzzer_Start(void)
{
	Buzzer_On(OCTAVE_6, SCALE_MI);
	_delay_ms(150);
	Buzzer_On(OCTAVE_6, SCALE_SOL);
	_delay_ms(150);
	Buzzer_On(OCTAVE_7, SCALE_DO);
	_delay_ms(150);
	Buzzer_Off();
}


void Buzzer_End(void)
{
	Buzzer_On(OCTAVE_7, SCALE_DO);
	_delay_ms(150);
	Buzzer_On(OCTAVE_6, SCALE_SOL);
	_delay_ms(150);
	Buzzer_On(OCTAVE_6, SCALE_MI);
	_delay_ms(150);
	Buzzer_On(OCTAVE_6, SCALE_DO);
	_delay_ms(150);
	Buzzer_Off();
}


void Buzzer_Error(void)
{
	Buzzer_On(OCTAVE_7, SCALE_DO);
	_delay_ms(50);
	Buzzer_Off();
	_delay_ms(50);
	Buzzer_On(OCTAVE_7, SCALE_DO);
	_delay_ms(50);
	Buzzer_Off();
	_delay_ms(150);
}


void Buzzer_Success(void)
{
	Buzzer_On(OCTAVE_7, SCALE_DO);
	_delay_ms(300);
	Buzzer_Off();
	_delay_ms(300);
	Buzzer_On(OCTAVE_7, SCALE_DO);
	_delay_ms(300);
	Buzzer_Off();
	_delay_ms(300);
	Buzzer_On(OCTAVE_7, SCALE_DO);
	_delay_ms(300);
	Buzzer_Off();
	_delay_ms(300);
	Buzzer_On(OCTAVE_7, SCALE_DO);
	_delay_ms(300);
	Buzzer_Off();
}


void Buzzer_Jig_Detect(void)
{
	Buzzer_On(OCTAVE_6, SCALE_MI);
	_delay_ms(150);
	Buzzer_On(OCTAVE_6, SCALE_SOL);
	_delay_ms(150);
	Buzzer_On(OCTAVE_7, SCALE_DO);
	_delay_ms(150);
	Buzzer_Off();
}


void Buzzer_Sw_Detect(void)
{
	Buzzer_On(OCTAVE_7, SCALE_DO);
	_delay_ms(150);
	Buzzer_On(OCTAVE_6, SCALE_SOL);
	_delay_ms(150);
	Buzzer_On(OCTAVE_6, SCALE_MI);
	_delay_ms(150);
	Buzzer_On(OCTAVE_6, SCALE_DO);
	_delay_ms(150);
	Buzzer_Off();
}