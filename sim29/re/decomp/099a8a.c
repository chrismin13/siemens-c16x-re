// nvm_cal_flash_to_ram @ 099a8a  (66 bytes)

/* Copies main calibration flash 0x0F0000..0x0FF7FF to external RAM 0x050000..0x05F7FF under
   PSW.IEN=0 with ADDRSEL2=0x504 then restores ADDRSEL2=0xF04 */

undefined4 nvm_cal_flash_to_ram(void)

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
  uVar3 = 0;
  uVar4 = 0xf;
  uVar5 = 0;
  uVar6 = 5;
  while( true ) {
    if (0xe < uVar4 && (uVar4 != 0xf || uVar3 >= 0xf7ff)) break;
    *(undefined2 *)((uint3)uVar5 + (uint3)uVar6 * 0x10000) =
         *(undefined2 *)((uint3)uVar3 + (uint3)uVar4 * 0x10000);
    bVar1 = 0xfffd < uVar5;
    uVar5 = uVar5 + 2;
    uVar6 = uVar6 + bVar1;
    bVar1 = 0xfffd < uVar3;
    uVar3 = uVar3 + 2;
    uVar4 = uVar4 + bVar1;
  }
  __atomic(2);
  ADDRSEL2 = 0xf04;
  PSW = uVar2;
  uVar2 = PSW;
  uVar2 = PSW;
  uVar2 = PSW;
  return CONCAT22((uVar4 - 0xf) - (ushort)(uVar3 < 0xf7ff),uVar3 + 0x801);
}


/* ---- disassembly ----
099a8a  push 0xff10
099a8c  bclr 0xff10.0xb
099a8e  atomic #0x2
099a90  mov 0xfe1a,#0x504
099a94  nop
099a96  mov r12,#0x0
099a98  mov r13,#0xf
099a9a  mov r14,#0x0
099a9c  mov r15,#0x5
099a9e  jmpr cc_UC,0x099ab0
099aa0  LAB_099aa0: exts r13, #0x1
099aa2  mov r4,[r12]
099aa4  exts r15, #0x1
099aa6  mov [r14],r4
099aa8  add r14,#0x2
099aaa  addc r15,#0x0
099aac  add r12,#0x2
099aae  addc r13,#0x0
099ab0  LAB_099ab0: mov r4,r12
099ab2  mov r5,r13
099ab4  mov r10,#0xf7ff
099ab8  mov r11,#0xf
099aba  sub r4,r10
099abc  subc r5,r11
099abe  jmpr cc_C,0x099aa0
099ac0  atomic #0x2
099ac2  mov 0xfe1a,#0xf04
099ac6  nop
099ac8  pop 0xff10
099aca  rets
*/
