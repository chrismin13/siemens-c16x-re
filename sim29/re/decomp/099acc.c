// nvm_cal_tail_to_ram @ 099acc  (70 bytes)

/* Copies calibration tail 0x0FFFF0..0x0FFFFF (16 B) from flash to external RAM 0x05FFF0..0x05FFFF
   with ADDRSEL2=0x504 then restores ADDRSEL2=0xF04 */

undefined4 nvm_cal_tail_to_ram(void)

{
  bool bVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  
  uVar2 = PSW;
  uVar5 = PSW;
  PSW = uVar5 & 0xf7ff;
  __atomic(2);
  ADDRSEL2 = 0x504;
  uVar3 = 0xfff0;
  uVar5 = 0xfff0;
  uVar6 = 5;
  for (uVar4 = 0xf; uVar4 < 0x10; uVar4 = uVar4 + bVar1) {
    *(undefined2 *)((uint3)uVar5 + (uint3)uVar6 * 0x10000) =
         *(undefined2 *)((uint3)uVar3 + (uint3)uVar4 * 0x10000);
    bVar1 = 0xfffd < uVar5;
    uVar5 = uVar5 + 2;
    uVar6 = uVar6 + bVar1;
    bVar1 = 0xfffd < uVar3;
    uVar3 = uVar3 + 2;
  }
  __atomic(2);
  ADDRSEL2 = 0xf04;
  PSW = uVar2;
  uVar2 = PSW;
  uVar2 = PSW;
  uVar2 = PSW;
  return CONCAT22(uVar4 - 0x10,uVar3);
}


/* ---- disassembly ----
099acc  push 0xff10
099ace  bclr 0xff10.0xb
099ad0  atomic #0x2
099ad2  mov 0xfe1a,#0x504
099ad6  nop
099ad8  mov r12,#0xfff0
099adc  mov r13,#0xf
099ade  mov r14,#0xfff0
099ae2  mov r15,#0x5
099ae4  jmpr cc_UC,0x099af6
099ae6  LAB_099ae6: exts r13, #0x1
099ae8  mov r4,[r12]
099aea  exts r15, #0x1
099aec  mov [r14],r4
099aee  add r14,#0x2
099af0  addc r15,#0x0
099af2  add r12,#0x2
099af4  addc r13,#0x0
099af6  LAB_099af6: mov r4,r12
099af8  mov r5,r13
099afa  mov r10,#0x0
099afc  mov r11,#0x10
099b00  sub r4,r10
099b02  subc r5,r11
099b04  jmpr cc_C,0x099ae6
099b06  atomic #0x2
099b08  mov 0xfe1a,#0xf04
099b0c  nop
099b0e  pop 0xff10
099b10  rets
*/
