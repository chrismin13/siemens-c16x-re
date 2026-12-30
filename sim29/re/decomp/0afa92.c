// obd_readiness_compute @ 0afa92  (422 bytes)

/* Scans all 127 fault paths (0x92316), checks OBD bit 0xF0CBE & 0x10 and readiness group 1..11 &
   trip bit 6 -> packs PID $01 readiness bytes 0xC3E3/E4 & 0xF688/8A */

undefined2 obd_readiness_compute(void)

{
  ushort uVar1;
  ushort uVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  ushort uVar6;
  byte bVar7;
  
  bVar5 = 0;
  bVar3 = 0;
  bVar7 = 0;
  bVar4 = 0;
  uVar6 = 0;
  do {
    uVar2 = uVar6 * 10;
    uVar1 = *(ushort *)((uint3)uVar2 + 0x9231e) & 0xf;
    if ((*(byte *)((uint3)(*(byte *)((uint3)(*(short *)((uint3)(uVar2 + 0x631a & 0x3fff) + 0xf0000)
                                             + 0x10U & 0x3fff) + 0xf0000) & 0xf) + 0xf0cbe) & 0x10)
        != 0) {
      switch(uVar1) {
      case 1:
        bVar7 = bVar7 | 0x40;
        break;
      case 2:
        bVar7 = bVar7 | 0x20;
        break;
      case 3:
        bVar7 = bVar7 | 0x10;
        break;
      case 4:
        bVar4 = bVar4 | 1;
        break;
      case 5:
        bVar4 = bVar4 | 4;
        break;
      case 6:
        bVar4 = bVar4 | 8;
        break;
      case 7:
        bVar4 = bVar4 | 0x20;
        break;
      case 8:
        bVar4 = bVar4 | 0x80;
        break;
      case 9:
        bVar4 = bVar4 | 2;
        break;
      case 10:
        bVar4 = bVar4 | 0x10;
        break;
      case 0xb:
        bVar4 = bVar4 | 0x40;
        break;
      default:
        bVar7 = bVar7 | 0x40;
      }
    }
    if (((*(ushort *)((uint3)(*(ushort *)((uint3)uVar2 + 0x9231c) & 0x3fff) + 0xf0000) & 0x40) != 0)
       && ((*(byte *)((uint3)(*(byte *)((uint3)(*(short *)((uint3)(uVar2 + 0x631a & 0x3fff) +
                                                          0xf0000) + 0x10U & 0x3fff) + 0xf0000) &
                             0xf) + 0xf0cbe) & 0x10) != 0)) {
      switch(uVar1) {
      case 1:
        bVar5 = bVar5 | 0x40;
        break;
      case 2:
        bVar5 = bVar5 | 0x20;
        break;
      case 3:
        bVar5 = bVar5 | 0x10;
        break;
      case 4:
        bVar3 = bVar3 | 1;
        break;
      case 5:
        bVar3 = bVar3 | 4;
        break;
      case 6:
        bVar3 = bVar3 | 8;
        break;
      case 7:
        bVar3 = bVar3 | 0x20;
        break;
      case 8:
        bVar3 = bVar3 | 0x80;
        break;
      case 9:
        bVar3 = bVar3 | 2;
        break;
      case 10:
        bVar3 = bVar3 | 0x10;
        break;
      case 0xb:
        bVar3 = bVar3 | 0x40;
        break;
      default:
        bVar5 = bVar5 | 0x40;
      }
    }
    uVar6 = uVar6 + 1;
  } while (uVar6 < 0x7f);
  DAT_00c3e3 = ((bVar5 | ~bVar7) & c_obd_rdy_supp_b << 4) + c_obd_rdy_supp_b;
  DAT_00c3e4 = c_obd_rdy_supp_c & (bVar3 | ~bVar4);
  bVar4 = DAT_00c3e3;
  bVar7 = DAT_00c3e4;
  v_obd_rdy_lo = (ushort)bVar4 * 0x100 + (ushort)bVar7;
  v_obd_rdy_hi = (ushort)c_obd_rdy_supp_c + (ushort)CARRY2((ushort)bVar4 * 0x100,(ushort)bVar7);
  return 0;
}


/* ---- disassembly ----
0afa92  mov [-r0],r9
0afa94  mov [-r0],r7
0afa96  mov [-r0],r6
0afa98  sub r0,#0x2
0afa9a  mov r12,#0x0
0afa9c  movb RL6,#0x0
0afa9e  mov r14,#0x0
0afaa0  movb RL7,#0x0
0afaa2  mov r13,#0x0
0afaa4  LAB_0afaa4: mov r1,r13
0afaa6  shl r1,#0x2
0afaa8  add r1,r13
0afaaa  shl r1,#0x1
0afaac  mov r4,[r1+#0x631c]
0afab0  mov [r0],[r4]
0afab2  mov r9,[r1+#0x631e]
0afab6  and r9,#0xf
0afaba  mov r2,#0x631a
0afabe  add r2,r1
0afac0  mov r5,[r2]
0afac2  movb RL4,[r5+#0x10]
0afac6  movbz r4,RL4
0afac8  and r4,#0xf
0afacc  movb RL5,[r4+#0xcbe]
0afad0  movbz r4,RL5
0afad2  and r4,#0x10
0afad6  cmp r4,#0x0
0afad8  jmpr cc_EQ,0x0afb3e
0afada  mov r4,r9
0afadc  sub r4,#0x1
0afade  cmp r4,#0xa
0afae2  default: jmpr cc_UGT,0x0afb2c
0afae4  shl r4,#0x1
0afae6  add r4,#0x62ea
0afaea  mov r4,[r4]
0afaec  switchD: jmpi cc_UC,[r4]
0afaee  caseD_2: mov r4,r14
0afaf0  orb RL4,#0x20
0afaf4  mov r14,r4
0afaf6  jmpr cc_UC,0x0afb3e
0afaf8  caseD_1: mov r4,r14
0afafa  orb RL4,#0x40
0afafe  mov r14,r4
0afb00  jmpr cc_UC,0x0afb3e
0afb02  caseD_4: orb RL7,#0x1
0afb04  jmpr cc_UC,0x0afb3e
0afb06  caseD_9: orb RL7,#0x2
0afb08  jmpr cc_UC,0x0afb3e
0afb0a  caseD_5: orb RL7,#0x4
0afb0c  jmpr cc_UC,0x0afb3e
0afb0e  caseD_6: orb RL7,#0x8
0afb12  jmpr cc_UC,0x0afb3e
0afb14  caseD_a: orb RL7,#0x10
0afb18  jmpr cc_UC,0x0afb3e
0afb1a  caseD_7: orb RL7,#0x20
0afb1e  jmpr cc_UC,0x0afb3e
0afb20  caseD_b: orb RL7,#0x40
0afb24  jmpr cc_UC,0x0afb3e
0afb26  caseD_8: orb RL7,#0x80
0afb2a  jmpr cc_UC,0x0afb3e
0afb2c  LAB_0afb2c: mov r4,r14
0afb2e  orb RL4,#0x40
0afb32  mov r14,r4
0afb34  jmpr cc_UC,0x0afb3e
0afb36  caseD_3: mov r4,r14
0afb38  orb RL4,#0x10
0afb3c  mov r14,r4
0afb3e  LAB_0afb3e: mov r4,[r0]
0afb40  jnb r4.0x6,0x0afbc2
0afb44  mov r5,[r2]
0afb46  movb RL4,[r5+#0x10]
0afb4a  movbz r4,RL4
0afb4c  and r4,#0xf
0afb50  movb RL5,[r4+#0xcbe]
0afb54  movbz r4,RL5
0afb56  and r4,#0x10
0afb5a  cmp r4,#0x0
0afb5c  jmpr cc_EQ,0x0afbc2
0afb5e  mov r4,r9
0afb60  sub r4,#0x1
0afb62  cmp r4,#0xa
0afb66  default: jmpr cc_UGT,0x0afbb0
0afb68  shl r4,#0x1
0afb6a  add r4,#0x6300
0afb6e  mov r4,[r4]
0afb70  switchD: jmpi cc_UC,[r4]
0afb72  caseD_2: mov r4,r12
0afb74  orb RL4,#0x20
0afb78  mov r12,r4
0afb7a  jmpr cc_UC,0x0afbc2
0afb7c  caseD_1: mov r4,r12
0afb7e  orb RL4,#0x40
0afb82  mov r12,r4
0afb84  jmpr cc_UC,0x0afbc2
0afb86  caseD_4: orb RL6,#0x1
0afb88  jmpr cc_UC,0x0afbc2
0afb8a  caseD_9: orb RL6,#0x2
0afb8c  jmpr cc_UC,0x0afbc2
0afb8e  caseD_5: orb RL6,#0x4
0afb90  jmpr cc_UC,0x0afbc2
0afb92  caseD_6: orb RL6,#0x8
0afb96  jmpr cc_UC,0x0afbc2
0afb98  caseD_a: orb RL6,#0x10
0afb9c  jmpr cc_UC,0x0afbc2
0afb9e  caseD_7: orb RL6,#0x20
0afba2  jmpr cc_UC,0x0afbc2
0afba4  caseD_b: orb RL6,#0x40
0afba8  jmpr cc_UC,0x0afbc2
0afbaa  caseD_8: orb RL6,#0x80
0afbae  jmpr cc_UC,0x0afbc2
0afbb0  LAB_0afbb0: mov r4,r12
0afbb2  orb RL4,#0x40
0afbb6  mov r12,r4
0afbb8  jmpr cc_UC,0x0afbc2
0afbba  caseD_3: mov r4,r12
0afbbc  orb RL4,#0x10
0afbc0  mov r12,r4
0afbc2  LAB_0afbc2: add r13,#0x1
0afbc4  cmp r13,#0x7f
0afbc8  jmpa cc_C,0x0afaa4
0afbcc  mov r4,r14
0afbce  cplb RL4
0afbd0  mov r5,r12
0afbd2  orb RL5,RL4
0afbd4  mov r12,r5
0afbd6  movb RL4,RL7
0afbd8  cplb RL4
0afbda  orb RL6,RL4
0afbdc  movbz r4,0x1d3d
0afbe0  shl r4,#0x4
0afbe2  mov r5,r12
0afbe4  andb RL5,RL4
0afbe6  addb RL5,0x1d3d
0afbea  movb 0xc3e3,RL5
0afbee  movb RL4,0x1d3e
0afbf2  andb RL4,RL6
0afbf4  movb 0xc3e4,RL4
0afbf8  movbz r4,0x1d3e
0afbfc  mov r5,#0x0
0afbfe  mov r5,r4
0afc00  mov r4,0xff1c
0afc04  movbz r10,0xc3e3
0afc08  mov r11,#0x0
0afc0a  mov r2,r10
0afc0c  shl r10,#0x8
0afc0e  shl r11,#0x8
0afc10  shr r2,#0x8
0afc12  or r11,r2
0afc14  add r4,r10
0afc16  addc r5,r11
0afc18  movbz r10,0xc3e4
0afc1c  mov r11,#0x0
0afc1e  add r4,r10
0afc20  addc r5,r11
0afc22  mov 0xf688,r4
0afc26  mov 0xf68a,r5
0afc2a  mov r15,#0x0
0afc2c  mov r4,r15
0afc2e  add r0,#0x2
0afc30  mov r6,[r0+]
0afc32  mov r7,[r0+]
0afc34  mov r9,[r0+]
0afc36  rets
*/
