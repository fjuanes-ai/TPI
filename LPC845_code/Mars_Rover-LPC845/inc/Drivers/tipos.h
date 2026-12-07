/*
 * tipos.h
 *
 *  Created on: 23 ago. 2026
 *      Author: mateo
 */

#ifndef DRIVERS_TIPOS_H_
#define DRIVERS_TIPOS_H_

/* TIPO DE DATOS GLOBALES */


/***********************************************************************************************************************************
 *** TIPO DE DATOS GLOBALES
 **********************************************************************************************************************************/
#define  	__I    				volatile const  /*Defines 'read only' permission */
#define  	__O    				volatile        /*Defines 'write only' permission */
#define  	__IO   				volatile        /*Defines 'read / write' permission */


typedef		unsigned char 		uint8_t;
typedef		signed char 		int8_t;
//typedef		char 		int8_t;
typedef		short unsigned int 	uint16_t;
typedef		short  int 			int16_t;
typedef		unsigned int 		uint32_t;
typedef		int 				int32_t;
typedef     unsigned long long int	uint64_t;

#endif /* TIPOS_H_ */
