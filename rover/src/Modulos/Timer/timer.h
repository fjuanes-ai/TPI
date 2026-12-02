/*
 * timer.h
 *
 *  Created on: 23 ago. 2026
 *      Author: mateo
 */

#ifndef MODULOS_TIMER_TIMER_H_
#define MODULOS_TIMER_TIMER_H_

#include "tipos.h"
#include "PerifericosTemporizados/PerifericoTemporizado.h"

typedef void (*Timer_Handler)(void);

class Timer : public PerifericoTemporizado
{
	protected:
		volatile uint32_t 	m_TmrRun;
		volatile bool  		m_TmrEvent;
		void   				(* m_TmrHandler ) (void);
		volatile bool  		m_TmrStandBy ;
		volatile uint8_t  	m_TmrBase ;
	public:
		enum 		bases_t 			{ DEC , SEG , MIN };
		enum 		ticks_t 			{ DECIMAS = 100 , SEGUNDOS = 10 , MINUTOS  = 60 };
		enum 		erroresTimers_t 	{ errorTimer , OKtimers };
		enum 		standby_t 			{ RUN , PAUSE };

		Timer( ) ;
		Timer(const Timer_Handler handler , const bases_t base );
		Timer( const bases_t base );

		void 		TimerStart( uint32_t time, const Timer_Handler handler , const bases_t base );
		void 		SetTimer(  uint32_t time );
		void 		GetTimer(  uint32_t &time) const;
		void 		StandByTimer( const standby_t accion );
		void 		TimerStop( void );
		void 		TimerStart( uint32_t time );
		void 		TmrEvent ( void );
		Timer& 		operator=( uint32_t t );
		bool 		operator!( );
		bool 		operator==( uint32_t t );
		friend bool operator==( uint32_t t , Timer &T );
		explicit 	operator bool () ;
		void 		handlerDelPeriferico( void );

		virtual 	~Timer();
};
#endif /* MODULOS_TIMER_TIMER_H_ */
