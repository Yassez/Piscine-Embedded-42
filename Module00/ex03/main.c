/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yzeghari <yzeghari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/05 13:51:18 by yzeghari          #+#    #+#             */
/*   Updated: 2026/10/06 12:37:32 by yzeghari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <avr/io.h>
#include <util/delay.h>

//14.2
// DDRX ->  data direction(input/outout)
// PORTX -> Switch ON/OFF the bit
// X -> section used

// https://wiki.jelectronique.com/doku.php?id=les_rebonds
// bounce duration is approximately 20 ms
// 1st if -> downward bounce when the button is released (in 2 and + iterations)
// 2nd if -> check if the button is pressed
// while -> upward bounce

int main(void)
{
	DDRD &= ~(1 << PD2);
	DDRB |= (1 << PB0);

	int i = 0;

	while (1)
	{
		if (!(PIND & (1 << PD2)))
		{
			_delay_ms(20);
			if (!(PIND & (1 << PD2)))
			{
				i++;
				while (!(PIND & (1 << PD2)));

				_delay_ms(20);
			}
		}

		if (i % 2 == 0)
			PORTB |= (1 << PB0);
		else
			PORTB &= ~(1 << PB0);
	}
}