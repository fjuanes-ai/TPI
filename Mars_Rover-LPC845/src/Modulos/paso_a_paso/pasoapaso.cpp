/*
 * pasoapaso.cpp
 *
 *  Created on: 21 sep. 2026
 *      Author: mateo
 */

#include <paso_a_paso/pasoapaso.h>
#include "Gpio/gpio.h"

/*Gpio LEDR(Gpio::PORT1,2,Gpio::PUSHPULL,Gpio::OUTPUT,Gpio::LOW);*/
Paso_a_paso::Paso_a_paso(uint8_t Ports[6],uint8_t Bits[6]):
m_giro(Ports[0],Bits[0],gpio::PUSHPULL,gpio::OUTPUT,gpio::HIGH),   /*cambia el sentido de giro*/
m_paso(Ports[1],Bits[1],gpio::PUSHPULL,gpio::OUTPUT,gpio::HIGH),    /*con este si se le envia una señal al pin genera un paso*/
m_M0(Ports[2],Bits[2],gpio::PUSHPULL,gpio::OUTPUT,gpio::HIGH),		/*estos 3 cambian el largo del paso , 1/4 ,1/6 ,1/8,1/16*/
m_M1(Ports[3],Bits[3],gpio::PUSHPULL,gpio::OUTPUT,gpio::HIGH),
m_M2(Ports[4],Bits[4],gpio::PUSHPULL,gpio::OUTPUT,gpio::HIGH),
m_Driver(Ports[5],Bits[5],gpio::PUSHPULL,gpio::OUTPUT,gpio::HIGH)  /*empieza prendido con 0 en el pin*/
{
	// TODO Auto-generat		ed constructor stub

	pushCallback();
}

Paso_a_paso::~Paso_a_paso() {
	// TODO Auto-generated destructor stub
}


void Paso_a_paso::on(){
m_on=1;
}

void Paso_a_paso::off(){
m_on=0;
}
void Paso_a_paso::GirarServo(giro Sentido, float32_t cantGrados,uint32_t Velocidad){
m_Velocidad=Velocidad;

if(Sentido){
m_giro.SetPin();
}else{
m_giro.ClrPin();
}

m_countPaso=cantGrados*4 ;   /*con relacion de engranajes 1/2 y el paso del motor (1,8) en total es 0.9*/
on();
m_coutPeriodo=0;
}

void Paso_a_paso::handlerDelPeriferico ( void )
{
	if(m_on){

		if(m_coutPeriodo==0){
		m_paso.SetPin();
		m_paso.ClrPin();
		m_countPaso+=(-0.9);
		m_coutPeriodo=m_Velocidad;

		}

		if(m_countPaso<= 0.9 && m_countPaso>= -0.9){
		off();
		}
m_coutPeriodo--;
}
return;
}


