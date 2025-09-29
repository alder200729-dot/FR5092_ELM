/*
 * main.s
 *
 *  Created on: 2022年11月18日
 *      Author: Administrator
 */

#include <xtensa/xtruntime.h>

	.extern	core_state

	.text

	//  (Place this alternate entry symbol *outside* the xtos_core_save()
	//   function, to avoid confusing debugging / profiling / etc.)
	.align	4
	.global	__reset_user_init
	.type   __reset_user_init,@function
__reset_user_init:
	movi a3, core_state

	//  Check the save area's signature:
	movi	a5, 0xB1C5AFED
	l32i	a4, a3, 0
	bne		a4, a5, 1f			// if bad, just return

	movi a2, 0xabcd
	//  Here, call0 is used as an unlimited range jump.  It does not return.
	call0	xtos_core_restore_nw

1:
	movi a2, 0
	ret
