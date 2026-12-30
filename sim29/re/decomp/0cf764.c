// lam_o2_up_thresh_calc_1s @ 0cf764  (74 bytes)

/* Task 0x43 (1 s Q3): computes 90% (0xCF9C) and 10% (0xCF9E) upstream O2 voltage transition
   thresholds from min/max swing 0xCEBA..0xCEB8 */

ushort lam_o2_up_thresh_calc_1s(void)

{
  short sVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  ushort uVar6;
  undefined4 uVar7;
  
  uVar6 = *(ushort *)((uint3)((ushort)PTR_DAT_0927cc & 0x3fff) + 0xf0000) >> 5 & 1;
  uVar2 = PSW;
  uVar3 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
  uVar3 = PSW;
  if ((uVar3 & 0x40) == 0) {
    sVar1 = DAT_00ceba;
    sVar5 = DAT_00ceb8;
    sVar5 = lib_mul_u16_shr16(sVar5 - sVar1,0xe666);
    DAT_00cf9c = (ushort)(sVar5 + sVar1) >> 6;
    sVar5 = DAT_00ceb8;
    uVar7 = lib_mul_u16_shr16(sVar5 - sVar1,(short)&c_fan_slew_dn);
    uVar6 = (ushort)((uint)uVar7 >> 0x10);
    DAT_00cf9e = (ushort)((short)uVar7 + sVar1) >> 6;
  }
  return uVar6;
}


/* ---- disassembly ----
0cf764  mov [-r0],r9
0cf766  mov r4,0x67cc
0cf76a  mov r5,[r4]
0cf76c  shr r5,#0x5
0cf76e  and r5,#0x1
0cf770  cmp r5,#0x0
0cf772  bmovn 0xff10.0x6,0xff10.0x3
0cf776  jb 0xff10.0x6,0x0cf7aa
0cf77a  mov r9,0xceba
0cf77e  mov r12,0xceb8
0cf782  sub r12,r9
0cf784  mov r13,#0xe666
0cf788  calls 0x098c20
0cf78c  add r4,r9
0cf78e  shr r4,#0x6
0cf790  mov 0xcf9c,r4
0cf794  mov r12,0xceb8
0cf798  sub r12,r9
0cf79a  mov r13,#0x1999
0cf79e  calls 0x098c20
0cf7a2  add r4,r9
0cf7a4  shr r4,#0x6
0cf7a6  mov 0xcf9e,r4
0cf7aa  LAB_0cf7aa: mov r9,[r0+]
0cf7ac  rets
*/
