// FUN_090ada @ 090ada  (32 bytes)

/* WARNING: Control flow encountered bad instruction data */

void FUN_090ada(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort in_r5;
  ushort unaff_r9;
  ushort in_r10;
  ushort in_r11;
  
  *(undefined2 *)((uint3)(unaff_r9 & 0x3fff) + 0xf0000) =
       *(undefined2 *)((uint3)(in_r11 & 0x3fff) + 0xf0000);
  *(undefined2 *)((uint3)(unaff_r9 & 0x3fff) + 0xf0000) =
       *(undefined2 *)((uint3)(in_r11 & 0x3fff) + 0xf0000);
  uVar1 = T4CON;
  T4CON = uVar1 | 0x39;
  *(undefined2 *)((uint3)(unaff_r9 & 0x3fff) + 0xf0000) =
       *(undefined2 *)((uint3)(in_r11 & 0x3fff) + 0xf0000);
  *(undefined2 *)((uint3)(in_r10 & 0x3fff) + 0xf0000) =
       *(undefined2 *)((uint3)(in_r5 & 0x3fff) + 0xf0000);
  *(undefined2 *)((uint3)(unaff_r9 & 0x3fff) + 0xf0000) =
       *(undefined2 *)((uint3)(in_r11 & 0x3fff) + 0xf0000);
  uVar1 = v_os_event_pend;
  v_os_event_pend = uVar1 | 8;
  *(undefined2 *)((uint3)(unaff_r9 & 0x3fff) + 0xf0000) =
       *(undefined2 *)((uint3)(in_r11 & 0x3fff) + 0xf0000);
  uVar2 = DPP0;
  uVar2 = DPP0;
  uVar2 = DPP0;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* ---- disassembly ----
090ada  mov [r9],[r11]
090adc  cmp r10,#0x7
090ade  subc r0,#0x0
090ae0  mov [r9],[r11]
090ae2  or 0xff44,#0x39
090ae6  mov [r9],[r11]
090ae8  mov [r10],[r5]
090aea  ror r0,#0x0
090aec  mov [r9],[r11]
090aee  rol r10,r6
090af0  bset 0xfd00.0x3
090af2  mov [r9],[r11]
090af4  add r10,r4
090af6  cmp 0xfe00,0x9bc8
*/
