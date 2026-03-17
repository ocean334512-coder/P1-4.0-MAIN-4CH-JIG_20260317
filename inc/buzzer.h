#ifndef BUZZER_H_
#define BUZZER_H_

#include "config.h"



#define		OCTAVE_1			0
#define		OCTAVE_2			1
#define		OCTAVE_3			2
#define		OCTAVE_4			3
#define		OCTAVE_5			4
#define		OCTAVE_6			5
#define		OCTAVE_7			6
#define		OCTAVE_8			7

#define		SCALE_DO			0
#define		SCALE_DO_S			1
#define		SCALE_RE			2
#define		SCALE_RE_S			3
#define		SCALE_MI			4
#define		SCALE_FA			5
#define		SCALE_FA_S			6
#define		SCALE_SOL			7
#define		SCALE_SOL_S			8
#define		SCALE_RA			9
#define		SCALE_RA_S			10
#define		SCALE_SI			11

void Buzzer_On(uint8_t octave, uint8_t scale);
void Buzzer_Off(void);

void Buzzer_Power_On(void);
void Buzzer_Start(void);
void Buzzer_End(void);
void Buzzer_Error(void);
void Buzzer_Success(void);

void Buzzer_Jig_Detect(void);

void Buzzer_Sw_Detect(void);

#endif /* BUZZER_H_ */