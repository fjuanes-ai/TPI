/*
 * pwm.cpp
 *
 *  Created on: 16 sep. 2026
 *      Author: mateo
 */

#include <PWM/pwm.h>
#include "LPC845.h"

uint32_t PWM::m_periodo = 0;
uint8_t  PWM::Count_PWM = 0;
PWM::activated PWM::m_Activated = OFF;

void PWM::on()
{
	SCT_STOP &=	~((0xFF<<0)|(0xFF<<16));
	SCT_STOP &= ~((1 << (1+m_Count_PWM)) | (1 << (16+m_Count_PWM)));

}

void PWM::off()
{
	SCT_STOP |=	((0xFF<<0)|(0xFF<<16));
	SCT_STOP |=(1<<(1+m_Count_PWM))|(1<<(16+m_Count_PWM));
}

void PWM::iniciarMotor(void)
{
						/*el primer constructor ajusta el SCTIMER*/
	if(m_Activated==OFF)
	{
		m_Activated=ON;
		SYSCON->SYSAHBCLKCTRL0 |= (1 <<8) | (1 <<7); /*se activa el SCT*/
		SYSCON->PRESETCTRL0 |=  (1<<8);
		SYSCON->SCTCLKSEL =(0<<0); /*selecciona el clock (Fro, main clock,etc)*/
		SYSCON->SCTCLKDIV =1;   /*divisor*/
		SCT_CONFIG |=(1 << 0);
		SCT_START |=	(0xF<<0)|(0xF<<16);
		SCT_STOP &= ~( (0xF<<0) | (0xF<<16) );
	}

	SYSCON->SYSAHBCLKCTRL0 |= (1 <<7);
	activarPin_PWM();
	SYSCON->SYSAHBCLKCTRL0 &= ~(1 <<7);			/*apaga la swm*/
}


void PWM::apagarMotor(void)
{
	SYSCON->SYSAHBCLKCTRL0 |=(1 <<7); /*activa el SMX*/
	SYSCON->SYSAHBCLKCTRL0 &=~(1 <<8); /*apagamos el SCT*/
	SYSCON->PRESETCTRL0 &= ~(1 << 8);
	SCT_CONFIG |=(1 << 0);
	SCT_START &=~	(0xFF<<0)|(0xFF<<16);
	SCT_STOP |=	(0xFF<<0)|(0xFF<<16);
	SYSCON->SYSAHBCLKCTRL0 &=~(1 <<7); /*apagamos el SMX*/
}

void PWM::activarPin_PWM()
{
	/*limpieza y seleccion de pines en funcion de la cantidad de objetos*/
	if(m_Count_PWM ==1)
	{
		SWM0->PINASSIGN.PINASSIGN7 &= ~(0xFF<<24);
		SWM0->PINASSIGN.PINASSIGN7  |= ((32*m_port+m_bit)<<24);
	}

	if(m_Count_PWM>=2 && m_Count_PWM<6)
	{
		SWM0->PINASSIGN.PINASSIGN8 &= ~(0xFF<<(8*m_Count_PWM-16));
		SWM0->PINASSIGN.PINASSIGN8 |= ((32*m_port+m_bit)<<(8*m_Count_PWM-16));
	}

	if(m_Count_PWM>=6 && m_Count_PWM<7)
	{
		SWM0->PINASSIGN.PINASSIGN9&= ~(0xFF<<(8*m_Count_PWM-48));
		SWM0->PINASSIGN.PINASSIGN9 |= ((32*m_port+m_bit)<<(8*m_Count_PWM-48));
	}

	return;
}

				/*recibe periodo y duty en ms*/
void PWM::ConfigPWM( uint32_t duty)
{
	m_duty = duty;
	/*if(m_Count_PWM<maxMATCHREL){*/

	SCT_MATCHREL[m_Count_PWM]=((30000000 /1000000)*duty);// duty =1000 = 1ms

	switch(m_Actividad)
	{
		case ALTA:
					switch(m_Count_PWM)
					{
						case 1:
								SCT_EV->EV1_CTRL = (1<<0) | (1<<12);   // evento 1 = MATCH1
								SCT_OUT->OUT0_CLR |= (1<<1);           // OUT0 sube en evento 1
								break;

						case 2:
								SCT_EV->EV2_CTRL=(2<<0)|(1<<12);
								SCT_OUT->OUT1_CLR |=(1<<2);		/* OUT SUBE EN EVENTO*/
								break;

						case 3:
								SCT_EV->EV3_CTRL=(3<<0)|(1<<12);
								SCT_OUT->OUT2_CLR=(1<<3);		/* OUT SUBE EN EVENTO*/
								break;

						case 4:
								SCT_EV->EV4_CTRL=(4<<0)|(1<<12);
								SCT_OUT->OUT3_CLR=(1<<4);		/* OUT SUBE EN EVENTO*/
								break;

						case 5:
								SCT_EV->EV5_CTRL=(5<<0)|(1<<12);
								SCT_OUT->OUT4_CLR=(1<<5);		/* OUT SUBE EN EVENTO*/
								break;

						case 6:
								SCT_EV->EV6_CTRL=(6<<0)|(1<<12);
								SCT_OUT->OUT5_CLR=(1<<6);		/* OUT SUBE EN EVENTO*/
								break;

						case 7:
								SCT_EV->EV7_CTRL=(7<<0)|(1<<12);
								SCT_OUT->OUT6_CLR=(1<<7);		/* OUT SUBE EN EVENTO*/
						break;
					}
					break;

		case BAJA:

					switch(m_Count_PWM)
					{
						case 1:
								SCT_EV->EV1_CTRL = (1<<0) | (1<<12); // evento 1 = MATCH1
								SCT_OUT->OUT0_SET |= (1<<1);         // OUT0 sube en evento 1
								break;

						case 2:
								SCT_EV->EV2_CTRL=(2<<0)|(1<<12);
								SCT_OUT->OUT1_SET |=(1<<2);		/* OUT SUBE EN EVENTO*/
								break;

						case 3:
								SCT_EV->EV3_CTRL=(3<<0)|(1<<12);
								SCT_OUT->OUT2_SET=(1<<3);		/* OUT SUBE EN EVENTO*/
								break;

						case 4:
								SCT_EV->EV4_CTRL=(4<<0)|(1<<12);
								SCT_OUT->OUT3_SET=(1<<4);		/* OUT SUBE EN EVENTO*/
								break;
						case 5:
								SCT_EV->EV5_CTRL=(5<<0)|(1<<12);
								SCT_OUT->OUT4_SET=(1<<5);		/* OUT SUBE EN EVENTO*/
								break;
						case 6:
								SCT_EV->EV6_CTRL=(6<<0)|(1<<12);
								SCT_OUT->OUT5_SET=(1<<6);		/* OUT SUBE EN EVENTO*/
								break;
						case 7:
								SCT_EV->EV7_CTRL=(7<<0)|(1<<12);
								SCT_OUT->OUT6_SET=(1<<7);		/* OUT SUBE EN EVENTO*/
								break;
					}
					break;
	}

	SCT_CTRL_L &= ~ (1 << 2)|(1 << 18);

	return;
}

void PWM::SetPeriodo(uint32_t periodo)
{
	m_periodo=periodo;
	SCT_MATCHREL[0]= ((30000000/ 10000)*(m_periodo));/*solo se puede tener un solo periodo, usa la frec del systick 30MHz*/
	SCT_EV->EV0_CTRL |= (0<<0) | (1<<12);

	SCT_EV->EV0_STATE = (0xFF<<0);
	SCT_EV->EV1_STATE = (0xFF<<0);
	SCT_EV->EV2_STATE = (0xFF<<0);
	SCT_EV->EV3_STATE = (0xFF<<0);
	SCT_EV->EV4_STATE = (0xFF<<0);
	SCT_EV->EV5_STATE = (0xFF<<0);
	SCT_EV->EV6_STATE = (0xFF<<0);
	SCT_EV->EV7_STATE = (0xFF<<0);


	switch(m_Actividad)
	{
		case ALTA:	/*evento 0 limpia el puerto*/
					SCT_OUT->OUT0_SET |= (1<<0);
					SCT_OUT->OUT1_SET |= (1<<0);
					SCT_OUT->OUT2_SET |= (1<<0);
					SCT_OUT->OUT3_SET |= (1<<0);
					SCT_OUT->OUT4_SET |= (1<<0);
					SCT_OUT->OUT5_SET |= (1<<0);
					SCT_OUT->OUT6_SET |= (1<<0);
					break;

		case BAJA:	/*evento 0 limpia el puerto*/
		 	 	 	SCT_OUT->OUT0_CLR |= (1<<0);
		 	 	 	SCT_OUT->OUT1_CLR |= (1<<0);
		 	 	 	SCT_OUT->OUT2_CLR |= (1<<0);
		 	 	 	SCT_OUT->OUT3_CLR |= (1<<0);
		 	 	 	SCT_OUT->OUT4_CLR |= (1<<0);
		 	 	 	SCT_OUT->OUT5_CLR |= (1<<0);
		 	 	 	SCT_OUT->OUT6_CLR |= (1<<0);
		 	 	 	break;
	}

	SCT_LIMIT =(1<<0);	/*SOLO EVENT0 REINICIA EL CONTADOR*/
	SCT_CTRL_L &= ~(1 << 2);

	return;
}

PWM::PWM(uint8_t port,uint8_t bit,bool Act)
{
	// TODO Auto-generated constructor stub
	m_port=port;
	m_bit=bit;
	m_Actividad=Act;
	Count_PWM++;
	m_Count_PWM=Count_PWM;
	iniciarMotor();
}

PWM::~PWM()
{
	// TODO Auto-generated destructor stub
	Count_PWM--;
	SCT_STOP |=	(1<<1)|(1<<17);
	if(Count_PWM==0)
	{
		apagarMotor();
	}
}

