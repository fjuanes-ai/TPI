/*********************************************
 *
 * ### secuencia.cpp ###
 * 
 * @brief           Descripción del módulo...
 * @date            Jun 10, 2026
 * @author          iyopolo
 *
 *********************************************/


/* ###########################################
 * ### INCLUDES ###
 * ########################################### */

#include "Aplicacion/secuencia.h"


/* ###########################################
 * ### MACROS & TIPOS DE DATOS PRIVADOS ###
 * ########################################### */
//


/* ###########################################
 * ### VARIABLES GLOBALES PÚBLICAS ###
 * ########################################### */
//


/* ###########################################
 * ### VARIABLES GLOBALES PRIVADAS ###
 * ########################################### */
Timer t1 (Timer);

LED led1( GPIO::PORT1, 0 );
LED led2( GPIO::PORT1, 2 );
static bool t3ON = false;


/* ###########################################
 * ### PROTOTIPOS DE FUNCIONES PRIVADAS ###
 * ########################################### */
void Seq1();
void Seq2();
void Seq3();
void Seq4();
void Seq5();
void Seq6();



/* ###########################################
 * ### FUNCIONES PRIVADAS ###
 * ########################################### */


/*********************************************
 * Seq1 (IRQ)
 *********************************************
 *
 *
 */
void Seq1()
{
	outputs.SET
	t1.TimerStart(1, Timer::SEG, Seq2);
}


/*********************************************
 * Seq2 (IRQ)
 *********************************************
 *
 *
 */
void Seq2()
{

	led1.Apagar();
	led2.Apagar();
//	t2.TimerStart(2, Timer::SEG, Seq2);

	switch (t3ON) {
		case false:
			t2.TimerStart(2, Timer::SEG, Seq3);
			t3ON = true;
		break;

		case true:
			t2.TimerStart(2, Timer::SEG, Seq1);
			t3ON = false;
		break;
	}
}


/*********************************************
 * Seq3 (IRQ)
 *********************************************
 *
 *
 */
void Seq3()
{
	led1.Apagar();
	led2.Encender();
	t3.TimerStart(4, Timer::SEG, Seq2);
//	t3ON = true;
}

/*********************************************
 * Seq4 (IRQ)
 *********************************************
 *
 *
 */
void Seq4() {
	led1.Apagar();
	led2.Encender();
	t4.TimerStart(6, Timer::DEC, Seq2);
//	t3ON = true;
}

/*********************************************
 * Seq5 (IRQ)
 *********************************************
 *
 *
 */
void Seq5() {
	led1.Apagar();
	led2.Encender();
	t5.TimerStart(3, Timer::SEG, Seq2);
//	t3ON = true;
}

/*********************************************
 * Seq6 (IRQ)
 *********************************************
 *
 *
 */
void Seq6() {
	led1.Apagar();
	led2.Encender();
	t6.TimerStart(4, Timer::DEC, Seq2);
//	t3ON = true;
}


/* ###########################################
 * ### FUNCIONES PÚBLICAS ###
 * ########################################### */

/*********************************************
 * SetupTimers
 *********************************************
 *
 *
 */
void SetupTimers() {
	Seq1();
}

