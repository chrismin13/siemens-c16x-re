// fuel_warmup_ect_1s @ 0d49bc  (26 bytes)

/* 1 s (0d3c98) & run-start (0d49b0): looks up warmup ECT factor 0xE31F from 12x8 ECT x start-ECT
   map 9392a (0xF8000) when 0xFD76.15 active */

void fuel_warmup_ect_1s(void)

{
  undefined1 uVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  uVar2 = DAT_00fd76;
  if ((uVar2 & 0x8000) != 0) {
    uVar3 = v_ect;
    uVar1 = v_ect_at_start;
    uVar3 = lib_map2d_u8_x8y8(0x792a,uVar3,uVar1);
    DAT_00e31f = uVar3;
  }
  return;
}


/* ---- disassembly ----
0d49bc  jnb 0xfd76.0xf,0x0d49d4
0d49c0  mov r12,#0x792a
0d49c4  movbz r13,0xe30e
0d49c8  movbz r14,0xe310
0d49cc  calls 0x0978a6
0d49d0  movb 0xe31f,RL4
0d49d4  LAB_0d49d4: rets
*/
