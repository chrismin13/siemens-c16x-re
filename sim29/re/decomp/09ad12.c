// FUN_09ad12 @ 09ad12  (26 bytes)

void FUN_09ad12(void)

{
  ushort uVar1;
  
  for (uVar1 = (ushort)&DAT_00e780; uVar1 < (ushort)&UNK_00e79f; uVar1 = uVar1 + 2) {
    *(undefined2 *)(uint3)uVar1 = 0;
  }
  DAT_00e776 = 0xffff;
  return;
}


/* ---- disassembly ----
09ad12  mov r12,#0xe780
09ad16  jmpr cc_UC,0x09ad20
09ad18  LAB_09ad18: mov r4,#0x0
09ad1a  mov r5,r12
09ad1c  add r12,#0x2
09ad1e  mov [r5],r4
09ad20  LAB_09ad20: cmp r12,#0xe79e
09ad24  jmpr cc_ULE,0x09ad18
09ad26  mov 0xe776,0xff1e
09ad2a  rets
*/
