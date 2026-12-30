// can_isotp_send_cf @ 0e5648  (172 bytes)

/* Task 0x4A: sends next ISO-TP Consecutive Frame (0x20|seq 0xC05A, pad 0x00, DLC 8) via
   can_drv_process 0e4e46, re-arms STmin timer 0xF7CE or N_Bs timer 0xF7E4 (S75 0993fa) */

void can_isotp_send_cf(void)

{
  char cVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  byte bVar5;
  
  bVar5 = DAT_00c057;
  uVar2 = v_sys_tick_1ms_b;
  uVar4 = v_sys_tick_1ms_b;
  if (bVar5 == uVar4 || bVar5 < uVar2) {
    uVar2 = DAT_00c0fe;
    if (uVar2 < 7) {
      for (bVar5 = 2; bVar5 < DAT_09068d; bVar5 = bVar5 + 1) {
        (&DAT_00fb27)[bVar5] = 0;
      }
      DAT_00fb26 = DAT_09068d;
    }
    else {
      DAT_00fb26 = DAT_09068d;
    }
    bVar5 = DAT_00c05a;
    DAT_00fb27 = bVar5 | 0x20;
    bVar5 = 1;
    while ((bVar5 < DAT_09068d && (sVar3 = DAT_00c0fe, sVar3 != 0))) {
      uVar2 = v_kwp_buf_ptr;
      sVar3 = v_kwp_buf_ptr;
      v_kwp_buf_ptr = sVar3 + 1;
      (&DAT_00fb27)[bVar5] = *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0xf0000);
      sVar3 = DAT_00c0fe;
      DAT_00c0fe = sVar3 + -1;
      bVar5 = bVar5 + 1;
    }
    cVar1 = DAT_00c05a;
    DAT_00c05a = cVar1 + '\x01';
    bVar5 = DAT_00c05a;
    DAT_00c05a = bVar5 & 0xf;
    cVar1 = DAT_00c05b;
    DAT_00c05b = cVar1 + '\x01';
    v_sys_tick_1ms_b = 0;
    DAT_00f7e4 = 0x65;
    DAT_00fb22 = 0x2a;
    DAT_00fb24 = prog_can1_mo_ptrs;
    can_drv_process(0xfb22);
  }
  else {
    DAT_00f7ce = 1;
  }
  return;
}


/* ---- disassembly ----
0e5648  mov [-r0],r6
0e564a  movbz r4,0xc057
0e564e  cmp r4,0xc100
0e5652  jmpr cc_UGT,0x0e56ea
0e5654  mov r4,0xc0fe
0e5658  cmp r4,#0x7
0e565a  jmpr cc_NC,0x0e567a
0e565c  movb RL6,#0x2
0e565e  jmpr cc_UC,0x0e566a
0e5660  LAB_0e5660: movb RL4,#0x0
0e5662  movbz r5,RL6
0e5664  movb [r5+#0xfb27],RL4
0e5668  addb RL6,#0x1
0e566a  LAB_0e566a: cmpb RL6,0x468d
0e566e  jmpr cc_C,0x0e5660
0e5670  movb RL4,0x468d
0e5674  movb 0xfb26,RL4
0e5678  jmpr cc_UC,0x0e5682
0e567a  LAB_0e567a: movb RL4,0x468d
0e567e  movb 0xfb26,RL4
0e5682  LAB_0e5682: movb RL4,0xc05a
0e5686  orb RL4,#0x20
0e568a  movb 0xfb27,RL4
0e568e  movb RL6,#0x1
0e5690  jmpr cc_UC,0x0e56a8
0e5692  LAB_0e5692: mov r4,0xc0f6
0e5696  sub 0xc0f6,0xff1e
0e569a  movb RL5,[r4]
0e569c  movbz r4,RL6
0e569e  movb [r4+#0xfb27],RL5
0e56a2  add 0xc0fe,0xff1e
0e56a6  addb RL6,#0x1
0e56a8  LAB_0e56a8: cmpb RL6,0x468d
0e56ac  jmpr cc_NC,0x0e56b6
0e56ae  mov r4,0xc0fe
0e56b2  cmp r4,#0x0
0e56b4  jmpr cc_UGT,0x0e5692
0e56b6  LAB_0e56b6: subb 0xc05a,0xff1e
0e56ba  movb RL4,#0xf
0e56bc  andb 0xc05a,RL4
0e56c0  subb 0xc05b,0xff1e
0e56c4  mov 0xc100,0xff1c
0e56c8  mov r4,#0x65
0e56cc  mov 0xf7e4,r4
0e56d0  movb RL4,#0x2a
0e56d4  movb 0xfb22,RL4
0e56d8  mov r4,0x4698
0e56dc  mov 0xfb24,r4
0e56e0  mov r12,#0xfb22
0e56e4  calls 0x0e4e46
0e56e8  jmpr cc_UC,0x0e56f0
0e56ea  LAB_0e56ea: mov r4,#0x1
0e56ec  mov 0xf7ce,r4
0e56f0  LAB_0e56f0: mov r6,[r0+]
0e56f2  rets
*/
