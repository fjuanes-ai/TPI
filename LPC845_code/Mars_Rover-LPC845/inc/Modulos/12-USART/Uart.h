/*******************************************************************************************************************************//**
 *
 * @file		uart.h
 * @brief		Breve descripción del objetivo del Módulo
 * @date		5 oct. 2022
 * @author		Ing. Marcelo Trujillo
 *
 **********************************************************************************************************************************/

/***********************************************************************************************************************************
 *** MODULO
 **********************************************************************************************************************************/

#ifndef I1_USART_UART_H_
#define I1_USART_UART_H_

/***********************************************************************************************************************************
 *** INCLUDES GLOBALES
 **********************************************************************************************************************************/
#include "Drivers/LPC845.h"
#include "ComunicacionAsincronica.h"

/***********************************************************************************************************************************
 *** DEFINES GLOBALES
 **********************************************************************************************************************************/

/***********************************************************************************************************************************
 *** MACROS GLOBALES
 **********************************************************************************************************************************/

/***********************************************************************************************************************************
 *** TIPO DE DATOS GLOBALES
 **********************************************************************************************************************************/

/***********************************************************************************************************************************
 *** VARIABLES GLOBALES
 **********************************************************************************************************************************/

/***********************************************************************************************************************************
 *** IMPLANTACION DE UNA CLASE
 **********************************************************************************************************************************/
#if defined (__cplusplus)
	extern "C" {
	void UART0_IRQHandler ( void );
	}
#endif
#if defined (__cplusplus)
	extern "C" {
	void UART1_IRQHandler ( void );
	}
#endif
#if defined (__cplusplus)
	extern "C" {
	void UART2_IRQHandler ( void );
	}
#endif
#if defined (__cplusplus)
	extern "C" {
	void PININT6_IRQHandler ( void );
	}
#endif
#if defined (__cplusplus)
	extern "C" {
	void  PININT7_IRQHandler( void );
	}
#endif

class Uart : public ComunicacionAsincronica
{
	private:
		USART_Type  *m_usart;
		uint8_t 	*m_bufferRX;	// Se pide con memoria dinámica según el tamaño máximo del buffer por constructor.
		uint32_t	m_inxRxIn , m_inxRxOut , m_maxRx;
		uint8_t 	*m_bufferTX;
		uint32_t	m_inxTxIn , m_inxTxOut , m_maxTx;
		bool m_flagTx;
		typedef enum {
			TXIDLE = 0x1 << 3,
			CTS = 0x1 << 4,
			DELTACTS = 0x1 << 5,
			TXDISSTAT = 0x1 << 6,
			OVERRUNINT = 0x1 << 8,
			DELTARXBRK = 0x1 << 11,
			START = 0x1 << 12,
			FRAMEERRINT = 0x1 << 13,
			PARITYERRINT = 0x1 << 14,
			RXNOISEINT = 0x1 << 15,
			ABERR = 0x1 << 16
		} STAT_FLAGS_t;
	public:
		typedef enum  { NoParidad , par = 2, impar} paridad_t;
		typedef enum  { siete_bits , ocho_bits } bits_de_datos;
		~Uart();
		Uart( uint8_t portTx , uint8_t pinTx , uint8_t portRx , uint8_t pinRx ,
				uint8_t usart,uint32_t baudrate, bits_de_datos BitsDeDatos, paridad_t paridad ,
				uint32_t maxRx , uint32_t maxTx);
		void Transmit ( const char * msg) ;
		void Transmit ( void * msg , uint32_t n );
		uint8_t Receive ( void * msg , uint32_t n );
		uint8_t Receive ( void * msg );
		void SetupLoop( bool loop );

		void UART_IRQHandler (void);
	private:
		uint8_t popRx (uint8_t * dato ) ;
		void pushRx ( uint8_t dato ) ;
		void pushTx ( uint8_t dato ) ;
		uint8_t popTx (uint8_t * dato ) ;
		void Tx_EnableInterupt (  void );
		void Tx_DisableInterupt (  void );
};

#endif /* I1_USART_UART_H_ */
