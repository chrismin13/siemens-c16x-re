// crk_ang_t5_period @ 09da62  (144 bytes)

/* angle action at teeth 24/54/84/114: 32-bit T5 timestamp (F740/F742, overflow F782) -> F788 = 180
   degCA period in T5 ticks (1.333 us), 0xFFFF if > 16 bit */

void crk_ang_t5_period(void)

{
  undefined1 *puVar1;
  short sVar2;
  
  sVar2 = v_t5_ovf;
  if ((v_crk_flags2 & 4) == 0) {
    if ((short)CAPREL < 0) {
      puVar1 = CAPREL;
      if ((-1 - (short)T5 < 0) && (__atomic(2), puVar1 = CAPREL, (T5IC & 0x80) == 0)) {
        puVar1 = CAPREL;
        sVar2 = v_t5_ovf + -1;
      }
    }
    else {
      __atomic(2);
      puVar1 = CAPREL;
      if ((T5IC & 0x80) != 0) {
        puVar1 = CAPREL;
        sVar2 = v_t5_ovf + 1;
      }
    }
  }
  else {
    puVar1 = T5;
    if ((short)T5 < 0) {
      if ((-1 - (short)T5 < 0) && (__atomic(2), (T5IC & 0x80) == 0)) {
        sVar2 = v_t5_ovf + -1;
      }
    }
    else {
      __atomic(2);
      if ((T5IC & 0x80) != 0) {
        sVar2 = v_t5_ovf + 1;
      }
    }
  }
  if ((v_crk_flags2 & 0x10) == 0) {
    v_crk_flags2 = v_crk_flags2 | 0x10;
  }
  else {
    v_seg_period_t5 = (short)puVar1 - (short)v_seg_stamp_t5;
    if (sVar2 - DAT_00f742 != (ushort)(puVar1 < v_seg_stamp_t5)) {
      v_seg_period_t5 = -1;
    }
  }
  v_seg_stamp_t5 = puVar1;
  DAT_00f742 = sVar2;
  FUN_09daf2();
  return;
}


/* ---- disassembly ----
09da62  jb 0xfd8e.0x2,0x09da94
09da66  mov r0,0xfe4a
09da6a  jmpr cc_N,0x09da7a
09da6c  atomic #0x2
09da6e  mov r1,0xf782
09da72  jnb 0xff66.0x7,0x09da92
09da76  add r1,#0x1
09da78  jmpr cc_UC,0x09da92
09da7a  LAB_09da7a: mov r1,0xf782
09da7e  cmp 0xff1e,0xfe46
09da82  jmpr cc_NN,0x09da92
09da84  atomic #0x2
09da86  jnb 0xff66.0x7,0x09da8c
09da8a  jmpr cc_UC,0x09da92
09da8c  LAB_09da8c: mov r1,0xf782
09da90  sub r1,#0x1
09da92  LAB_09da92: jmpr cc_UC,0x09dac0
09da94  LAB_09da94: mov r0,0xfe46
09da98  jmpr cc_N,0x09daa8
09da9a  atomic #0x2
09da9c  mov r1,0xf782
09daa0  jnb 0xff66.0x7,0x09dac0
09daa4  add r1,#0x1
09daa6  jmpr cc_UC,0x09dac0
09daa8  LAB_09daa8: mov r1,0xf782
09daac  cmp 0xff1e,0xfe46
09dab0  jmpr cc_NN,0x09dac0
09dab2  atomic #0x2
09dab4  jnb 0xff66.0x7,0x09daba
09dab8  jmpr cc_UC,0x09dac0
09daba  LAB_09daba: mov r1,0xf782
09dabe  sub r1,#0x1
09dac0  LAB_09dac0: jb 0xfd8e.0x4,0x09dad0
09dac4  bset 0xfd8e.0x4
09dac6  mov 0xf740,r0
09daca  mov 0xf742,r1
09dace  jmpr cc_UC,0x09daf0
09dad0  LAB_09dad0: mov r5,r0
09dad2  sub r5,0xf740
09dad6  mov 0xf740,r0
09dada  mov r0,r1
09dadc  subc r0,0xf742
09dae0  mov 0xf742,r1
09dae4  cmp r0,#0x0
09dae6  jmpr cc_EQ,0x09daec
09dae8  mov r5,0xff1e
09daec  LAB_09daec: mov 0xf788,r5
09daf0  LAB_09daf0: jmpr cc_UC,0x09daf2
*/
