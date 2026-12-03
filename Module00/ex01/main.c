/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yzeghari <yzeghari@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/05 13:51:07 by yzeghari          #+#    #+#             */
/*   Updated: 2026/10/06 12:10:31 by yzeghari         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <avr/io.h>

//14.2
// DDRX ->  data direction(input/outout)
// PORTX -> Switch ON/OFF the bit
// X -> section used

int main()
{
	DDRB |= (1 << PB0);

	PORTB |= (1 << PB0);
	// PORTB &= ~(1 << PB0); Eteindre la LED
}