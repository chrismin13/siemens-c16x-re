// sys_time32_elapsed_us @ 0e87ec  (164 bytes)

/* Elapsed microseconds since stored 32-bit T1 timestamp at [R12]: reads current timestamp via
   0e8890, scales delta by 0x2AAA/4096 (2.6665 us/tick), saturates to 0xFFFFFFFF (S75 0965ac) */

undefined4 sys_time32_elapsed_us(ushort param_1)

{
  ushort uVar1;
  ushort uVar2;
  uint uVar3;
  uint uVar4;
  short sVar5;
  short sVar6;
  
  uVar1 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  sVar5 = *(short *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
  sys_time32_read(param_1);
  uVar2 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  uVar3 = (uint)(uVar2 - uVar1) * 0x2aaa;
  uVar4 = (uint)((*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) - sVar5) -
                (ushort)(uVar2 < uVar1)) * 0x2aaa + (uVar3 >> 0x10);
  uVar1 = (ushort)uVar4;
  if (uVar4 < 0x40000000) {
    uVar2 = (ushort)uVar3 >> 0xe;
    sVar5 = uVar1 * 4 + uVar2;
    sVar6 = ((short)(uVar4 >> 0x10) * 2 + (ushort)CARRY2(uVar1,uVar1)) * 2 +
            (ushort)CARRY2(uVar1 * 2,uVar1 * 2) + (ushort)CARRY2(uVar1 * 4,uVar2);
  }
  else {
    sVar5 = -1;
    sVar6 = -1;
  }
  return CONCAT22(sVar6,sVar5);
}


/* ---- disassembly ----
0e87ec  mov [-r0],r12
0e87ee  mov [-r0],r9
0e87f0  mov [-r0],r8
0e87f2  mov [-r0],r7
0e87f4  mov [-r0],r6
0e87f6  mov r8,[r12]
0e87f8  mov r9,[r12+#0x2]
0e87fc  mov r12,[r0+#0x8]
0e8800  calls 0x0e8890
0e8804  mov r4,[r0+#0x8]
0e8808  mov r6,[r4+]
0e880a  mov r7,[r4]
0e880c  sub r6,r8
0e880e  subc r7,r9
0e8810  mov r4,r6
0e8812  mov r5,r7
0e8814  mov r4,r5
0e8816  mov r5,0xff1c
0e881a  mov r8,r4
0e881c  mov r4,#0x2aaa
0e8820  mulu r8,r4
0e8822  mov r9,0xfe0c
0e8826  mov r8,0xfe0e
0e882a  mov r4,r6
0e882c  mov r2,#0x2aaa
0e8830  mulu r4,r2
0e8832  mov r5,0xfe0c
0e8836  mov r4,0xfe0e
0e883a  mov r6,r4
0e883c  mov r7,r5
0e883e  mov r4,r6
0e8840  mov r5,r7
0e8842  mov r4,r5
0e8844  mov r5,0xff1c
0e8848  add r8,r4
0e884a  addc r9,r5
0e884c  cmp r9,#0x4000
0e8850  jmpr cc_NE,0x0e8854
0e8852  cmp r8,#0x0
0e8854  LAB_0e8854: jmpr cc_C,0x0e8860
0e8856  mov r4,#0xffff
0e885a  mov r5,#0xffff
0e885e  jmpr cc_UC,0x0e8884
0e8860  LAB_0e8860: mov r4,r8
0e8862  mov r5,r9
0e8864  add r4,r4
0e8866  addc r5,r5
0e8868  add r4,r4
0e886a  addc r5,r5
0e886c  mov r10,#0xffff
0e8870  mov r11,#0x0
0e8872  and r10,r6
0e8874  and r11,r7
0e8876  mov r2,r11
0e8878  shr r10,#0xe
0e887a  shr r11,#0xe
0e887c  shl r2,#0x2
0e887e  or r10,r2
0e8880  add r4,r10
0e8882  addc r5,r11
0e8884  LAB_0e8884: mov r6,[r0+]
0e8886  mov r7,[r0+]
0e8888  mov r8,[r0+]
0e888a  mov r9,[r0+]
0e888c  add r0,#0x2
0e888e  rets
*/
