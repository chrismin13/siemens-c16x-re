// FUN_09ad2c @ 09ad2c  (42 bytes)

void FUN_09ad2c(void)

{
  ushort uVar1;
  
  for (uVar1 = (ushort)&DAT_00c1f8; uVar1 < (ushort)&UNK_00c87b; uVar1 = uVar1 + 2) {
    *(undefined2 *)(uint3)uVar1 = 0;
  }
  for (uVar1 = (ushort)&DAT_00fdf2; uVar1 < (ushort)&UNK_00fdfb; uVar1 = uVar1 + 2) {
    *(undefined2 *)(uint3)uVar1 = 0;
  }
  return;
}


/* ---- disassembly ----
09ad2c  mov r12,#0xc1f8
09ad30  jmpr cc_UC,0x09ad3a
09ad32  LAB_09ad32: mov r4,#0x0
09ad34  mov r5,r12
09ad36  add r12,#0x2
09ad38  mov [r5],r4
09ad3a  LAB_09ad3a: cmp r12,#0xc87a
09ad3e  jmpr cc_ULE,0x09ad32
09ad40  mov r12,#0xfdf2
09ad44  jmpr cc_UC,0x09ad4e
09ad46  LAB_09ad46: mov r4,#0x0
09ad48  mov r5,r12
09ad4a  add r12,#0x2
09ad4c  mov [r5],r4
09ad4e  LAB_09ad4e: cmp r12,#0xfdfa
09ad52  jmpr cc_ULE,0x09ad46
09ad54  rets
*/
