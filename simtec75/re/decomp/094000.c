// io_adc_init @ 094000  (358 bytes)

/* WARNING: Removing unreachable block (ram,0x094102) */
/* WARNING: Removing unreachable block (ram,0x09410c) */
/* WARNING: Removing unreachable block (ram,0x09403a) */
/* WARNING: Removing unreachable block (ram,0x0940e8) */
/* WARNING: Removing unreachable block (ram,0x0940f4) */
/* WARNING: Removing unreachable block (ram,0x0940fe) */
/* WARNING: Removing unreachable block (ram,0x094112) */
/* WARNING: Removing unreachable block (ram,0x09411c) */
/* WARNING: Removing unreachable block (ram,0x09410e) */
/* WARNING: Removing unreachable block (ram,0x09411e) */
/* WARNING: Removing unreachable block (ram,0x09413c) */
/* WARNING: Removing unreachable block (ram,0x09413a) */
/* WARNING: Removing unreachable block (ram,0x0940ac) */
/* WARNING: Removing unreachable block (ram,0x094090) */
/* WARNING: Removing unreachable block (ram,0x0940c8) */
/* ADC init at power-up: 16 single conversions (ADCON 0x280|ch, busy-wait <=46 T1 ticks) into
   v_adc_res[], primes 8 external-mux channels (latch 0xA000 bits0-2) into v_adc_mux[], then sets
   PEC2 (src ADDAT, dst 0xF9AC), PECC2=0x2FF, ADCIC=0x7A, ADEIC=0x77 */

void io_adc_init(void)

{
  ushort uVar1;
  
  uVar1 = 0;
  do {
    do {
    } while ((uVar1 & 0x100) != 0);
    *(undefined2 *)((int3)&v_adc_res + (uint3)((0xf - uVar1) * 2)) = ADDAT;
    uVar1 = uVar1 + 1;
  } while (uVar1 < 0x10);
  uVar1 = 0;
  do {
    *(undefined2 *)((int3)&v_adc_inj_res + (uint3)(uVar1 << 1)) = 0;
    uVar1 = uVar1 + 1;
  } while (uVar1 < 5);
  __atomic(3);
  __atomic(3);
  __atomic(3);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* ---- disassembly ----
094000  mov [-r0],r8
094002  mov 0xf9ac,0xfea0
094006  extr #0x1
094008  mov 0xf9ac,0xfea0
09400c  mov 0xf9ac,0xfea0
094010  extr #0x1
094012  mov 0xf9ac,0xfea0
094016  mov 0xf9ac,0xff1c
09401a  mov r8,#0x0
09401c  LAB_09401c: bclr 0xffa0.0x7
09401e  mov r12,r8
094020  or r12,#0x280
094024  mov 0xffa0,r12
094028  mov r12,0xfe52
09402c  jnb 0xffa0.0x8,0x09404c
094030  mov r13,0xfe52
094034  sub r13,r12
094036  cmp r13,#0x2e
09403a  jmpr cc_NC,0x09404c
09403c  LAB_09403c: jnb 0xffa0.0x8,0x09404c
094040  mov r13,0xfe52
094044  sub r13,r12
094046  cmp r13,#0x2e
09404a  jmpr cc_C,0x09403c
09404c  LAB_09404c: mov r12,0xfea0
094050  mov r13,#0xf
094052  sub r13,r8
094054  shl r13,#0x1
094056  mov [r13+#0xf9ac],r12
09405a  add r8,#0x1
09405c  cmp r8,#0x10
094060  jmpr cc_C,0x09401c
094062  mov r8,#0x0
094064  LAB_094064: mov r12,#0x0
094066  mov r13,r8
094068  shl r13,#0x1
09406a  mov [r13+#0xf9a2],r12
09406e  add r8,#0x1
094070  cmp r8,#0x5
094072  jmpr cc_C,0x094064
094074  movb RL1,#0x7
094076  movb 0xced6,RL1
09407a  mov r8,r12
09407c  LAB_09407c: movb RL1,0xced6
094080  addb RL1,#0x1
094082  andb RL1,#0x7
094084  movb 0xced6,RL1
094088  movb RL1,0xced6
09408c  jnb r1.0x0,0x094094
094090  bset 0xfd06.0x0
094092  jmpr cc_UC,0x094096
094094  LAB_094094: bclr 0xfd06.0x0
094096  LAB_094096: atomic #0x3
094098  mov r12,0xfd06
09409c  extp 0x2, #0x1
0940a0  mov 0x2000,r12
0940a4  movb RL1,0xced6
0940a8  jnb r1.0x1,0x0940b0
0940ac  bset 0xfd06.0x1
0940ae  jmpr cc_UC,0x0940b2
0940b0  LAB_0940b0: bclr 0xfd06.0x1
0940b2  LAB_0940b2: atomic #0x3
0940b4  mov r12,0xfd06
0940b8  extp 0x2, #0x1
0940bc  mov 0x2000,r12
0940c0  movb RL1,0xced6
0940c4  caseD_e5: jnb r1.0x2,0x0940cc
0940c8  bset 0xfd06.0x2
0940ca  jmpr cc_UC,0x0940ce
0940cc  LAB_0940cc: bclr 0xfd06.0x2
0940ce  caseD_f5: atomic #0x3
0940d0  mov r12,0xfd06
0940d4  extp 0x2, #0x1
0940d8  mov 0x2000,r12
0940dc  mov r12,0xfe52
0940e0  mov r13,0xfe52
0940e4  sub r13,r12
0940e6  cmp r13,#0x1
0940e8  jmpr cc_NC,0x0940f4
0940ea  LAB_0940ea: mov r13,0xfe52
0940ee  sub r13,r12
0940f0  cmp r13,#0x1
0940f2  jmpr cc_C,0x0940ea
0940f4  LAB_0940f4: bclr 0xffa0.0x7
0940f6  mov 0xffa0,#0x280
0940fa  mov r12,0xfe52
0940fe  jnb 0xffa0.0x8,0x09411e
094102  caseD_d5: mov r13,0xfe52
094106  sub r13,r12
094108  cmp r13,#0x2e
09410c  jmpr cc_NC,0x09411e
09410e  LAB_09410e: jnb 0xffa0.0x8,0x09411e
094112  mov r13,0xfe52
094116  sub r13,r12
094118  cmp r13,#0x2e
09411c  jmpr cc_C,0x09410e
09411e  LAB_09411e: mov 0xf9ca,0xfea0
094122  mov r12,0xf9ca
094126  and r12,#0x3ff
09412a  movbz r13,0xced6
09412e  shl r13,#0x1
094130  mov [r13+#0xf992],r12
094134  add r8,#0x1
094136  cmp r8,#0x8
09413a  jmpr cc_C,0x09407c
09413c  mov 0xfea0,#0x0
094140  extr #0x1
094142  mov 0xfea0,#0x0
094146  mov r12,#0xf9ac
09414a  mov 0xfcea,r12
09414e  mov r12,#0xfea0
094152  mov 0xfce8,r12
094156  mov 0xfec4,#0x2ff
09415a  mov 0xff98,#0x7a
09415e  mov 0xff9a,#0x77
094162  mov r8,[r0+]
094164  rets
*/
