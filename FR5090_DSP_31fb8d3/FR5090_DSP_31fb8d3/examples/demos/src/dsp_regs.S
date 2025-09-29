/*
 * dsp_regs.S
 *
 *  Created on: 2022Äê11ÔÂ15ÈÕ
 *      Author: owen
 */

.global     dsp_regs_save
    .type       dsp_regs_save,@function
    .align      4
dsp_regs_save:

    entry   a1, 16

    ae_s64.i    aed4, a2, 0
    ae_s64.i    aed5, a2, 8
    ae_s64.i    aed6, a2, 16
    ae_s64.i    aed7, a2, 24
    ae_s64.i    aed8, a2, 32
    ae_s64.i    aed9, a2, 40
    ae_s64.i    aed10, a2, 48
    ae_s64.i    aed11, a2, 56
    addi    a2, a2, 64

    ae_s64.i    aed12, a2, 0
    ae_s64.i    aed13, a2, 8
    ae_s64.i    aed14, a2, 16
    ae_s64.i    aed15, a2, 24
    ae_salign64.i   u0, a2, 32
    ae_salign64.i   u1, a2, 40
    ae_salign64.i   u2, a2, 48
    ae_salign64.i   u3, a2, 56
    addi    a2, a2, 64

    ae_s64.i    aed0, a2, 0
    ae_s64.i    aed1, a2, 8
    ae_s64.i    aed2, a2, 16
    ae_s64.i    aed3, a2, 24

    retw

.global     dsp_regs_restore
    .type       dsp_regs_restore,@function
    .align      4
dsp_regs_restore:

    entry   a1, 16

    ae_l64.i    aed4, a2, 0
    ae_l64.i    aed5, a2, 8
    ae_l64.i    aed6, a2, 16
    ae_l64.i    aed7, a2, 24
    ae_l64.i    aed8, a2, 32
    ae_l64.i    aed9, a2, 40
    ae_l64.i    aed10, a2, 48
    ae_l64.i    aed11, a2, 56
    addi    a2, a2, 64

    ae_l64.i    aed12, a2, 0
    ae_l64.i    aed13, a2, 8
    ae_l64.i    aed14, a2, 16
    ae_l64.i    aed15, a2, 24
    ae_lalign64.i   u0, a2, 0
    ae_lalign64.i   u1, a2, 8;
    ae_lalign64.i   u2, a2, 16
    ae_lalign64.i   u3, a2, 24
    addi    a2, a2, 64

    ae_l64.i    aed0, a2, 0
    ae_l64.i    aed1, a2, 8
    ae_l64.i    aed2, a2, 16
    ae_l64.i    aed3, a2, 24

    retw
