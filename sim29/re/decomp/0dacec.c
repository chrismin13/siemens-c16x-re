// obd_ubatt_diag @ 0dacec  (174 bytes)

/* 100 ms (task 0x26): battery voltage high (>0xF2148) / low (<0xF2150) OBD monitor reporting DTC
   0x3E via 0ae28c -> fault flag 0xFD86.3 */

ushort obd_ubatt_diag(void)

{
  short sVar1;
  byte bVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  char cVar6;
  ushort uVar7;
  byte bVar8;
  
  obd_inh_ubatt_diag();
  uVar7 = v_mon_flags_fd22;
  if (((uVar7 & 2) == 0) && (uVar7 = v_eng_state_flags, (uVar7 & 0x200) == 0)) {
    bVar8 = 0x10;
    bVar2 = v_ubatt;
    if (DAT_0f2148 < bVar2) {
      bVar8 = 0x11;
    }
    else {
      bVar2 = v_ubatt;
      if (bVar2 < DAT_0f2150) {
        bVar8 = 0x12;
      }
    }
  }
  else {
    bVar8 = 0;
  }
  sVar1 = (short)(bVar8 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_092588 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092588 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
  if (sVar1 == 0) {
    uVar7 = *(ushort *)((uint3)((ushort)PTR_DAT_092588 & 0x3fff) + 0xf0000) >> 8 & 1;
  }
  else {
    if (((*(ushort *)((uint3)((ushort)PTR_DAT_092588 & 0x3fff) + 0xf0000) & 0x200) == 0) ||
       ((bVar8 & 0xf) != 0)) {
      obd_fault_report_deb(0x3e,bVar8,DAT_0f174c,DAT_0f17a2,1);
      uVar7 = PSW;
      cVar6 = (char)((uVar7 & 0x40) >> 6);
    }
    else {
      cVar6 = '\0';
    }
    uVar7 = (ushort)cVar6;
  }
  uVar3 = PSW;
  uVar4 = PSW;
  uVar5 = PSW;
  PSW = uVar5 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
  uVar3 = v_sens_pwr_flags;
  uVar5 = PSW;
  uVar4 = v_sens_pwr_flags;
  v_sens_pwr_flags = uVar4 & 0xfff7 | ((uVar5 & 0x40) >> 6) << 3;
  return uVar7;
}


/* ---- disassembly ----
0dacec  mov [-r0],r6
0dacee  calls 0x09ff56
0dacf2  jb 0xfd22.0x1,0x0dad1e
0dacf6  jb 0xfd30.0x9,0x0dad1e
0dacfa  movb RL6,#0x10
0dacfe  movb RL4,0xe382
0dad02  cmpb RL4,0x2148
0dad06  jmpr cc_ULE,0x0dad0e
0dad08  movb RL6,#0x11
0dad0c  jmpr cc_UC,0x0dad20
0dad0e  LAB_0dad0e: movb RL4,0xe382
0dad12  cmpb RL4,0x2150
0dad16  jmpr cc_NC,0x0dad20
0dad18  movb RL6,#0x12
0dad1c  jmpr cc_UC,0x0dad20
0dad1e  LAB_0dad1e: movb RL6,#0x0
0dad20  LAB_0dad20: movbz r4,RL6
0dad22  and r4,#0x10
0dad26  ashr r4,#0x4
0dad28  mov r5,0x6588
0dad2c  and r4,#0x1
0dad2e  shl r4,#0x4
0dad30  mov r2,[r5]
0dad32  and r2,#0xffef
0dad36  or r2,r4
0dad38  shr r4,#0x4
0dad3a  mov [r5],r2
0dad3c  cmp r4,#0x0
0dad3e  jmpr cc_EQ,0x0dad80
0dad40  jmpr cc_UC,0x0dad42
0dad42  LAB_0dad42: mov r4,0x6588
0dad46  mov r5,[r4]
0dad48  jnb r5.0x9,0x0dad5e
0dad4c  jmpr cc_UC,0x0dad4e
0dad4e  LAB_0dad4e: movbz r4,RL6
0dad50  and r4,#0xf
0dad54  cmp r4,#0x0
0dad56  jmpr cc_NE,0x0dad5e
0dad58  jmpr cc_UC,0x0dad5a
0dad5a  LAB_0dad5a: movb RL4,#0x0
0dad5c  jmpr cc_UC,0x0dad7c
0dad5e  LAB_0dad5e: mov r4,#0x1
0dad60  mov [-r0],r4
0dad62  mov r12,#0x3e
0dad66  movbz r13,RL6
0dad68  movbz r14,0x174c
0dad6c  movbz r15,0x17a2
0dad70  calls 0x0ae28c
0dad74  add r0,#0x2
0dad76  movb RL4,#0x0
0dad78  bmov r4.0x0,0xff10.0x6
0dad7c  LAB_0dad7c: movbs r4,RL4
0dad7e  jmpr cc_UC,0x0dad8c
0dad80  LAB_0dad80: mov r4,0x6588
0dad84  mov r5,[r4]
0dad86  shr r5,#0x8
0dad88  and r5,#0x1
0dad8a  mov r4,r5
0dad8c  LAB_0dad8c: cmp r4,#0x0
0dad8e  bmovn 0xff10.0x6,0xff10.0x3
0dad92  bmov 0xfd86.0x3,0xff10.0x6
0dad96  mov r6,[r0+]
0dad98  rets
*/
