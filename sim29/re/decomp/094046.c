// mon_cnt_dec @ 094046  (46 bytes)

/* complement-checked byte debounce counter [R12]/~[R13] -= 1 down to 0;
   mismatch->0xFD9A.7/0xFDF0.14 (S75 0a4f50) */

void mon_cnt_dec(ushort param_1,ushort param_2)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  
  cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  if (*(byte *)((uint3)(param_1 & 0x3fff) + 0xf0000) !=
      (byte)~*(byte *)((uint3)(param_2 & 0x3fff) + 0xf0000)) {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  if (cVar1 != '\0') {
    bVar2 = cVar1 - 1;
    *(byte *)((uint3)(param_1 & 0x3fff) + 0xf0000) = bVar2;
    *(byte *)((uint3)(param_2 & 0x3fff) + 0xf0000) = ~bVar2;
    if (*(byte *)((uint3)(param_1 & 0x3fff) + 0xf0000) != bVar2) {
      uVar3 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar3 | 0x80;
      uVar3 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar3 & 0xbfff;
    }
  }
  return;
}


/* ---- disassembly ----
094046  mov [-r0],r6
094048  movb RL6,[r12]
09404a  movb RL4,[r12]
09404c  movb RL5,[r13]
09404e  cplb RL5
094050  cmpb RL4,RL5
094052  jmpr cc_EQ,0x094058
094054  bset 0xfd9a.0x7
094056  bclr 0xfdf0.0xe
094058  LAB_094058: cmpb RL6,#0x0
09405a  jmpr cc_EQ,0x094070
09405c  subb RL6,#0x1
09405e  movb [r12],RL6
094060  movb RL4,RL6
094062  cplb RL4
094064  movb [r13],RL4
094066  movb RL4,[r12]
094068  cmpb RL4,RL6
09406a  jmpr cc_EQ,0x094070
09406c  bset 0xfd9a.0x7
09406e  bclr 0xfdf0.0xe
094070  LAB_094070: mov r6,[r0+]
094072  rets
*/
