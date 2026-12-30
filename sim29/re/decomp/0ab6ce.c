// odo_trip_1s @ 0ab6ce  (54 bytes)

/* 1 s (task 0x42 0d2aac): computes trip distance since key-on 0xCA3C:3E =
   saturating_sub_u32(NVM_odo 0xC2B8:BA, keyon_odo 0xCA4C:4E) */

undefined4 odo_trip_1s(void)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  
  uVar2 = v_odo_total_lo;
  uVar3 = v_odo_total_hi;
  uVar4 = v_odo_keyon_lo;
  uVar5 = v_odo_keyon_hi;
  sVar1 = (uVar3 - uVar5) - (ushort)(uVar2 < uVar4);
  if (sVar1 == 0 && uVar2 - uVar4 == 0 || (uVar3 < uVar5 || uVar3 == uVar5 && uVar2 < uVar4)) {
    v_odo_trip_lo = 0;
    v_odo_trip_hi = 0;
    return CONCAT22(sVar1,uVar2 - uVar4);
  }
  uVar2 = v_odo_total_lo;
  sVar1 = v_odo_total_hi;
  uVar3 = v_odo_keyon_lo;
  sVar6 = v_odo_keyon_hi;
  sVar1 = (sVar1 - sVar6) - (ushort)(uVar2 < uVar3);
  v_odo_trip_lo = uVar2 - uVar3;
  v_odo_trip_hi = sVar1;
  return CONCAT22(sVar1,uVar2 - uVar3);
}


/* ---- disassembly ----
0ab6ce  mov r4,0xc2b8
0ab6d2  mov r5,0xc2ba
0ab6d6  sub r4,0xca4c
0ab6da  subc r5,0xca4e
0ab6de  jmpr cc_ULE,0x0ab6fa
0ab6e0  mov r4,0xc2b8
0ab6e4  mov r5,0xc2ba
0ab6e8  sub r4,0xca4c
0ab6ec  subc r5,0xca4e
0ab6f0  mov 0xca3c,r4
0ab6f4  mov 0xca3e,r5
0ab6f8  rets
0ab6fa  LAB_0ab6fa: mov 0xca3c,0xff1c
0ab6fe  mov 0xca3e,0xff1c
0ab702  rets
*/
