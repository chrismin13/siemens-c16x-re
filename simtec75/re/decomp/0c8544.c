// idle_vbatt_floor_1s @ 0c8544  (60 bytes)

/* task 0x1D (1 s via 0c850c): ramps low-battery idle floor 0xE17C at 0x70422 (10 rpm/s) between
   0xE17E (780 rpm) and 0xE17E + 0x70838 (+200 = 980 rpm) per 0xFD5E.1 */

void idle_vbatt_floor_1s(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00e17e;
  if ((v_idle_revlim_flags & 2) != 0) {
    uVar1 = DAT_00e17e + c_idle_vbatt_offset;
  }
  if (v_idle_floor_vbatt < uVar1) {
    if (v_idle_floor_vbatt + c_idle_vbatt_rate <= uVar1) {
      v_idle_floor_vbatt = v_idle_floor_vbatt + c_idle_vbatt_rate;
      return;
    }
  }
  else if (uVar1 <= v_idle_floor_vbatt - c_idle_vbatt_rate) {
    v_idle_floor_vbatt = v_idle_floor_vbatt - c_idle_vbatt_rate;
    return;
  }
  DAT_00f66c = 0;
  v_idle_floor_vbatt = uVar1;
  return;
}


/* ---- disassembly ----
0c8544  mov r12,0xe17e
0c8548  jnb 0xfd5e.0x1,0x0c8552
0c854c  mov r13,0x838
0c8550  add r12,r13
0c8552  LAB_0c8552: cmp r12,0xe17c
0c8556  jmpr cc_ULE,0x0c8568
0c8558  movbz r13,0x422
0c855c  add 0xe17c,r13
0c8560  cmp r12,0xe17c
0c8564  jmpr cc_NC,0x0c857e
0c8566  jmpr cc_UC,0x0c8576
0c8568  LAB_0c8568: movbz r13,0x422
0c856c  sub 0xe17c,r13
0c8570  cmp r12,0xe17c
0c8574  jmpr cc_ULE,0x0c857e
0c8576  LAB_0c8576: mov 0xe17c,r12
0c857a  mov 0xf66c,0xff1c
0c857e  LAB_0c857e: rets
*/
