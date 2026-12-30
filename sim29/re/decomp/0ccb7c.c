// sys_wdm_qa_pack_result @ 0ccb7c  (46 bytes)

/* Level-3 WDM Q/A self-test result packer: computes
   ((0xE485-0xE29C)+0xE29B+0xE295+256*0xE296)^(0xFDBA&0xFF00) -> 0xD4D6 matched against DO-NOT-EDIT
   table 0xF57BC by 0e7858 (S75 0c799c) */

void sys_wdm_qa_pack_result(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  ushort uVar6;
  
  bVar5 = v_wdm_qa_perm_tq._1_1_;
  bVar4 = v_wdm_qa_tq_act;
  bVar3 = v_wdm_qa_dem_raw;
  bVar1 = DAT_00e295;
  bVar2 = DAT_00e296;
  uVar6 = v_wdm_qa_flags_b;
  v_wdm_qa_result =
       ((ushort)bVar5 - (ushort)bVar4) + (ushort)bVar3 + (ushort)bVar1 + (ushort)bVar2 * 0x100 ^
       uVar6 & 0xff00;
  return;
}


/* ---- disassembly ----
0ccb7c  movbz r4,0xe485
0ccb80  movbz r5,0xe29c
0ccb84  sub r4,r5
0ccb86  movbz r5,0xe29b
0ccb8a  add r4,r5
0ccb8c  movbz r5,0xe295
0ccb90  add r4,r5
0ccb92  movbz r5,0xe296
0ccb96  shl r5,#0x8
0ccb98  add r4,r5
0ccb9a  mov r5,0xfdba
0ccb9e  and r5,#0xff00
0ccba2  xor r4,r5
0ccba4  mov 0xd4d6,r4
0ccba8  rets
*/
