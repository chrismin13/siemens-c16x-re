// ign_can_fault_diag_100ms @ 0b2754  (188 bytes)

/* 100 ms diagnostic (task 0x51 0d2a86) for DTC 0x1B (0x9242A): check 0xE0A7 == 0xFF when synced,
   call 0x0AE28C with 0xF1725/0xF177B */

void ign_can_fault_diag_100ms(void)

{
  ushort uVar1;
  char cVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  ign_can_fault_flag_upd();
  uVar4 = DAT_00fdaa;
  if (((uVar4 & 0x1000) == 0) || (uVar4 = v_ign_flags_a, (uVar4 & 0x800) != 0)) {
    uVar4 = 0;
  }
  else {
    cVar2 = v_can_fuel_level;
    if (cVar2 == -1) {
      uVar4 = 0x71;
    }
    else {
      uVar4 = 0xb0;
    }
  }
  uVar1 = (uVar4 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_09242a & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_09242a & 0x3fff) + 0xf0000) & 0xffef | uVar1 << 4;
  if ((uVar1 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_09242a & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((uVar4 & 0xf) != 0)))) {
    obd_fault_report_deb(0x1b,uVar4,DAT_0f1725,DAT_0f177b,1);
    uVar3 = PSW;
  }
  uVar3 = PSW;
  uVar4 = PSW;
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
  uVar3 = v_ign_flags_a;
  uVar1 = PSW;
  uVar4 = v_ign_flags_a;
  v_ign_flags_a = uVar4 & 0xfbff | ((uVar1 & 0x40) >> 6) << 10;
  uVar3 = PSW;
  uVar4 = PSW;
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
  uVar3 = v_ign_flags_a;
  uVar1 = PSW;
  uVar4 = v_ign_flags_a;
  v_ign_flags_a = uVar4 & 0xfdff | ((uVar1 & 0x40) >> 6) << 9;
  DAT_00e146 = (byte)*(undefined2 *)((uint3)((ushort)PTR_DAT_09242a & 0x3fff) + 0xf0000) & 0xf;
  return;
}


/* ---- disassembly ----
0b2754  mov [-r0],r9
0b2756  calls 0x0aff60
0b275a  jnb 0xfdaa.0xc,0x0b2778
0b275e  jb 0xfd38.0xb,0x0b2778
0b2762  movb RL4,0xe0a7
0b2766  cmpb RL4,#0xff
0b276a  jmpr cc_NE,0x0b2772
0b276c  mov r9,#0x71
0b2770  jmpr cc_UC,0x0b277a
0b2772  LAB_0b2772: mov r9,#0xb0
0b2776  jmpr cc_UC,0x0b277a
0b2778  LAB_0b2778: mov r9,#0x0
0b277a  LAB_0b277a: mov r4,#0x10
0b277e  and r4,r9
0b2780  shr r4,#0x4
0b2782  mov r5,0x642a
0b2786  and r4,#0x1
0b2788  shl r4,#0x4
0b278a  mov r2,[r5]
0b278c  and r2,#0xffef
0b2790  or r2,r4
0b2792  shr r4,#0x4
0b2794  mov [r5],r2
0b2796  cmp r4,#0x0
0b2798  jmpr cc_EQ,0x0b27d8
0b279a  jmpr cc_UC,0x0b279c
0b279c  LAB_0b279c: mov r4,0x642a
0b27a0  mov r5,[r4]
0b27a2  jnb r5.0x9,0x0b27b6
0b27a6  jmpr cc_UC,0x0b27a8
0b27a8  LAB_0b27a8: mov r4,#0xf
0b27aa  and r4,r9
0b27ac  cmp r4,#0x0
0b27ae  jmpr cc_NE,0x0b27b6
0b27b0  jmpr cc_UC,0x0b27b2
0b27b2  LAB_0b27b2: movb RL4,#0x0
0b27b4  jmpr cc_UC,0x0b27d4
0b27b6  LAB_0b27b6: mov r4,#0x1
0b27b8  mov [-r0],r4
0b27ba  mov r12,#0x1b
0b27be  mov r13,r9
0b27c0  movbz r14,0x1725
0b27c4  movbz r15,0x177b
0b27c8  calls 0x0ae28c
0b27cc  add r0,#0x2
0b27ce  movb RL4,#0x0
0b27d0  bmov r4.0x0,0xff10.0x6
0b27d4  LAB_0b27d4: movbs r4,RL4
0b27d6  jmpr cc_UC,0x0b27e4
0b27d8  LAB_0b27d8: mov r4,0x642a
0b27dc  mov r5,[r4]
0b27de  shr r5,#0x8
0b27e0  and r5,#0x1
0b27e2  mov r4,r5
0b27e4  LAB_0b27e4: cmp r4,#0x0
0b27e6  bmovn 0xff10.0x6,0xff10.0x3
0b27ea  bmov 0xfd38.0xa,0xff10.0x6
0b27ee  mov r4,0x642a
0b27f2  mov r5,[r4]
0b27f4  shr r5,#0x5
0b27f6  and r5,#0x1
0b27f8  cmp r5,#0x0
0b27fa  bmovn 0xff10.0x6,0xff10.0x3
0b27fe  bmov 0xfd38.0x9,0xff10.0x6
0b2802  mov r5,[r4]
0b2804  and r5,#0xf
0b2808  movb 0xe146,RL5
0b280c  mov r9,[r0+]
0b280e  rets
*/
