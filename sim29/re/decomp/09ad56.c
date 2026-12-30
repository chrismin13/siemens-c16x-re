// sys_warm_ram_clear @ 09ad56  (106 bytes)

/* Zeroes protected warm-RAM ranges (0xE76E..0xE7FF, 0xFDFC..0xFDFF) and sets v_ram_blk_csum
   0xE776=0xFFFF (called by 0d1460, 0e8352) */

void sys_warm_ram_clear(void)

{
  ushort uVar1;
  
  for (uVar1 = 0xe7a0; uVar1 < 0xe7ff; uVar1 = uVar1 + 2) {
    *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 0;
  }
  for (uVar1 = 0xfdfe; uVar1 < 0xfdff; uVar1 = uVar1 + 2) {
    *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 0;
  }
  for (uVar1 = 0xe76e; uVar1 < 0xe77f; uVar1 = uVar1 + 2) {
    *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 0;
  }
  for (uVar1 = 0xfdfc; uVar1 < 0xfdfd; uVar1 = uVar1 + 2) {
    *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 0;
  }
  for (uVar1 = 0xe780; uVar1 < 0xe79f; uVar1 = uVar1 + 2) {
    *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 0;
  }
  v_ram_blk_csum = 0xffff;
  return;
}


/* ---- disassembly ----
09ad56  mov r12,#0xe7a0
09ad5a  jmpr cc_UC,0x09ad64
09ad5c  LAB_09ad5c: mov r4,#0x0
09ad5e  mov r5,r12
09ad60  add r12,#0x2
09ad62  mov [r5],r4
09ad64  LAB_09ad64: cmp r12,#0xe7fe
09ad68  jmpr cc_ULE,0x09ad5c
09ad6a  mov r12,#0xfdfe
09ad6e  jmpr cc_UC,0x09ad78
09ad70  LAB_09ad70: mov r4,#0x0
09ad72  mov r5,r12
09ad74  add r12,#0x2
09ad76  mov [r5],r4
09ad78  LAB_09ad78: cmp r12,#0xfdfe
09ad7c  jmpr cc_ULE,0x09ad70
09ad7e  mov r12,#0xe76e
09ad82  jmpr cc_UC,0x09ad8c
09ad84  LAB_09ad84: mov r4,#0x0
09ad86  mov r5,r12
09ad88  add r12,#0x2
09ad8a  mov [r5],r4
09ad8c  LAB_09ad8c: cmp r12,#0xe77e
09ad90  jmpr cc_ULE,0x09ad84
09ad92  mov r12,#0xfdfc
09ad96  jmpr cc_UC,0x09ada0
09ad98  LAB_09ad98: mov r4,#0x0
09ad9a  mov r5,r12
09ad9c  add r12,#0x2
09ad9e  mov [r5],r4
09ada0  LAB_09ada0: cmp r12,#0xfdfc
09ada4  jmpr cc_ULE,0x09ad98
09ada6  mov r12,#0xe780
09adaa  jmpr cc_UC,0x09adb4
09adac  LAB_09adac: mov r4,#0x0
09adae  mov r5,r12
09adb0  add r12,#0x2
09adb2  mov [r5],r4
09adb4  LAB_09adb4: cmp r12,#0xe79e
09adb8  jmpr cc_ULE,0x09adac
09adba  mov 0xe776,0xff1e
09adbe  rets
*/
