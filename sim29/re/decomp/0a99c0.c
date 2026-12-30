// evap_valve_drv_diag @ 0a99c0  (312 bytes)

/* Diagnoses EVAP purge solenoid smart-FET driver faults (0xF858/5A/5C/5E/60 bit 4: S2G/S2B/OL) ->
   DTC 0x5E (0xF1724/0xF177A), sets 0xFDF4.13 and fallback duty 0xE0E8 (0xF18C4/C5) */

void evap_valve_drv_diag(void)

{
  short sVar1;
  char cVar2;
  ushort uVar3;
  ushort uVar4;
  byte bVar5;
  
  bVar5 = 0;
  uVar3 = DAT_00f860;
  if ((uVar3 & 0x10) == 0) {
    uVar3 = DAT_00fdaa;
    if ((((uVar3 & 0x4000) == 0) || (uVar3 = v_eng_state_flags, (uVar3 & 0x200) != 0)) ||
       (cVar2 = v_evap_pwm_duty, cVar2 == '\0')) {
      uVar3 = DAT_00f858;
      DAT_00f858 = uVar3 & 0xffef;
      uVar3 = DAT_00f85a;
      DAT_00f85a = uVar3 & 0xffef;
      uVar3 = DAT_00f85c;
      DAT_00f85c = uVar3 & 0xffef;
    }
    else {
      bVar5 = 0x10;
      uVar3 = DAT_00f85e;
      if ((uVar3 & 0x10) != 0) {
        uVar3 = DAT_00f858;
        if ((uVar3 & 0x10) == 0) {
          uVar3 = DAT_00f85a;
          if ((uVar3 & 0x10) == 0) {
            uVar3 = DAT_00f85c;
            bVar5 = 0x10;
            if ((uVar3 & 0x10) != 0) {
              uVar3 = DAT_00f85c;
              DAT_00f85c = uVar3 & 0xffef;
              bVar5 = 0x14;
            }
          }
          else {
            uVar3 = DAT_00f85a;
            DAT_00f85a = uVar3 & 0xffef;
            bVar5 = 0x12;
          }
        }
        else {
          uVar3 = DAT_00f858;
          DAT_00f858 = uVar3 & 0xffef;
          bVar5 = 0x11;
        }
      }
    }
  }
  sVar1 = (short)(bVar5 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_0926c8 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_0926c8 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
  if ((sVar1 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_0926c8 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((bVar5 & 0xf) != 0)))) {
    obd_fault_report_deb(0x5e,bVar5,DAT_0f1724,DAT_0f177a,1);
  }
  uVar3 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
  uVar4 = PSW;
  uVar3 = v_sys_cfg_flags;
  v_sys_cfg_flags = uVar3 & 0xdfff | ((uVar4 & 0x40) >> 6) << 0xd;
  uVar3 = v_sys_cfg_flags;
  if ((uVar3 & 0x2000) == 0) {
    DAT_00e0e8 = 0;
  }
  else if ((*(ushort *)((uint3)((ushort)PTR_DAT_0926c8 & 0x3fff) + 0xf0000) & 2) == 0) {
    DAT_00e0e8 = DAT_0f18c5;
  }
  else {
    DAT_00e0e8 = DAT_0f18c4;
  }
  return;
}


/* ---- disassembly ----
0a99c0  mov [-r0],r6
0a99c2  movb RL6,#0x0
0a99c4  mov r4,0xf860
0a99c8  and r4,#0x10
0a99cc  cmp r4,#0x0
0a99ce  jmpr cc_NE,0x0a9a4e
0a99d0  jnb 0xfdaa.0xe,0x0a9a30
0a99d4  jb 0xfd30.0x9,0x0a9a30
0a99d8  movb RL4,0xe0ec
0a99dc  cmpb RL4,#0x0
0a99de  jmpr cc_EQ,0x0a9a30
0a99e0  movb RL6,#0x10
0a99e4  mov r4,0xf85e
0a99e8  and r4,#0x10
0a99ec  cmp r4,#0x0
0a99ee  jmpr cc_EQ,0x0a9a4e
0a99f0  mov r4,0xf858
0a99f4  and r4,#0x10
0a99f8  cmp r4,#0x0
0a99fa  jmpr cc_NE,0x0a9a42
0a99fc  mov r4,0xf85a
0a9a00  and r4,#0x10
0a9a04  cmp r4,#0x0
0a9a06  jmpr cc_EQ,0x0a9a16
0a9a08  movb RL6,#0x12
0a9a0c  mov r4,#0xffef
0a9a10  and 0xf85a,r4
0a9a14  jmpr cc_UC,0x0a9a4e
0a9a16  LAB_0a9a16: mov r4,0xf85c
0a9a1a  and r4,#0x10
0a9a1e  cmp r4,#0x0
0a9a20  jmpr cc_EQ,0x0a9a4e
0a9a22  movb RL6,#0x14
0a9a26  mov r4,#0xffef
0a9a2a  and 0xf85c,r4
0a9a2e  jmpr cc_UC,0x0a9a4e
0a9a30  LAB_0a9a30: mov r4,#0xffef
0a9a34  and 0xf858,r4
0a9a38  and 0xf85a,r4
0a9a3c  and 0xf85c,r4
0a9a40  jmpr cc_UC,0x0a9a4e
0a9a42  LAB_0a9a42: movb RL6,#0x11
0a9a46  mov r4,#0xffef
0a9a4a  and 0xf858,r4
0a9a4e  LAB_0a9a4e: movbz r4,RL6
0a9a50  and r4,#0x10
0a9a54  ashr r4,#0x4
0a9a56  mov r5,0x66c8
0a9a5a  and r4,#0x1
0a9a5c  shl r4,#0x4
0a9a5e  mov r2,[r5]
0a9a60  and r2,#0xffef
0a9a64  or r2,r4
0a9a66  shr r4,#0x4
0a9a68  mov [r5],r2
0a9a6a  cmp r4,#0x0
0a9a6c  jmpr cc_EQ,0x0a9aae
0a9a6e  jmpr cc_UC,0x0a9a70
0a9a70  LAB_0a9a70: mov r4,0x66c8
0a9a74  mov r5,[r4]
0a9a76  jnb r5.0x9,0x0a9a8c
0a9a7a  jmpr cc_UC,0x0a9a7c
0a9a7c  LAB_0a9a7c: movbz r4,RL6
0a9a7e  and r4,#0xf
0a9a82  cmp r4,#0x0
0a9a84  jmpr cc_NE,0x0a9a8c
0a9a86  jmpr cc_UC,0x0a9a88
0a9a88  LAB_0a9a88: movb RL4,#0x0
0a9a8a  jmpr cc_UC,0x0a9aaa
0a9a8c  LAB_0a9a8c: mov r4,#0x1
0a9a8e  mov [-r0],r4
0a9a90  mov r12,#0x5e
0a9a94  movbz r13,RL6
0a9a96  movbz r14,0x1724
0a9a9a  movbz r15,0x177a
0a9a9e  calls 0x0ae28c
0a9aa2  add r0,#0x2
0a9aa4  movb RL4,#0x0
0a9aa6  bmov r4.0x0,0xff10.0x6
0a9aaa  LAB_0a9aaa: movbs r4,RL4
0a9aac  jmpr cc_UC,0x0a9aba
0a9aae  LAB_0a9aae: mov r4,0x66c8
0a9ab2  mov r5,[r4]
0a9ab4  shr r5,#0x8
0a9ab6  and r5,#0x1
0a9ab8  mov r4,r5
0a9aba  LAB_0a9aba: cmp r4,#0x0
0a9abc  bmovn 0xff10.0x6,0xff10.0x3
0a9ac0  bmov 0xfdf4.0xd,0xff10.0x6
0a9ac4  jnb 0xfdf4.0xd,0x0a9af0
0a9ac8  mov r4,0x66c8
0a9acc  mov r5,[r4]
0a9ace  and r5,#0xf
0a9ad2  movb RL6,RL5
0a9ad4  movbz r5,RL6
0a9ad6  and r5,#0x2
0a9ad8  cmp r5,#0x0
0a9ada  jmpr cc_EQ,0x0a9ae6
0a9adc  movb RL4,0x18c4
0a9ae0  movb 0xe0e8,RL4
0a9ae4  jmpr cc_UC,0x0a9af4
0a9ae6  LAB_0a9ae6: movb RL4,0x18c5
0a9aea  movb 0xe0e8,RL4
0a9aee  jmpr cc_UC,0x0a9af4
0a9af0  LAB_0a9af0: movb 0xe0e8,0xff1c
0a9af4  LAB_0a9af4: mov r6,[r0+]
0a9af6  rets
*/
