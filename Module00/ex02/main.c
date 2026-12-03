/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yzeghari <yzeghari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/05 13:51:12 by yzeghari          #+#    #+#             */
/*   Updated: 2026/10/07 16:31:00 by yzeghari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <avr/io.h>
#include <util/delay.h>

//14.2
// DDRX ->  data direction(input/outout)
// PORTX -> Switch ON/OFF the bit
// PINX -> get the data
// X -> section used

int main()
{
	DDRD &= ~(1 << PD2);
	DDRB |= (1 << PB0);

	while (1)
	{
		if (PIND & (1 << PD2))
		{
			PORTB &= ~(1 << PB0); //eteind la lumiere
		}
		else
		{
			PORTB |= (1 << PB0); //allume
		}
	}
}