/*
 * PerifericoTemporizado.h
 *
 *  Created on: 23 ago. 2026
 *      Author: mateo
 */

#ifndef MODULOS_PERIFERICOSTEMPORIZADOS_PERIFERICOTEMPORIZADO_H_
#define MODULOS_PERIFERICOSTEMPORIZADOS_PERIFERICOTEMPORIZADO_H_

#include "tipos.h"
#include <vector>
/*
 * Ojo que si los métodos virtuale puros no están definidos, cuando queremos hacer un objeto de el
 * siguiente error:
 * "undefined reference to 'vtable..."
 * AL definir los métodos virtuales agregando {}, el problema se resuelve
 *
 * **/

/*! \class PerifericoTemporizado PerifericoTemporizado.h
 *  \brief Clase que representa los perifericos que requieren un motor de timer para ser atendidos
 *
 *
 */

class PerifericoTemporizado
{
	private:
		void(*m_HandlerDelPeriferico)(void);
	public:
		PerifericoTemporizado(void(*Callback)(void) = nullptr);
		virtual void handlerDelPeriferico(void)
		{
			if(m_HandlerDelPeriferico)
			m_HandlerDelPeriferico ();
		};
		void InstalarPerifericoTemporizado (PerifericoTemporizado *);
		virtual ~PerifericoTemporizado(){};
		void pushCallback (void);
};

extern std::vector<PerifericoTemporizado*> g_ListaDePerifericos;

#endif /* MODULOS_PERIFERICOSTEMPORIZADOS_PERIFERICOTEMPORIZADO_H_ */
