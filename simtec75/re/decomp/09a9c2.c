// sys_l2_romtest_init @ 09a9c2  (280 bytes)

/* Sets up the running ROM test of the safety monitor: adds up the block tables 0x901F0 (program
   0x9099C-0x90A5E and 0xA3000-0xA88B4) and 0x90200 (calibration 0x73A00-0x73ADE and
   0x7E5EE-0x7E9BC) and splits each into about 45 steps (0xE7B4, 0xE7C2); start value of the sums
   0xA5A5A5A5 */

void sys_l2_romtest_init(void)

{
  ushort uVar1;
  
  DAT_00fd92 = DAT_00fd92 | 0x8000;
  if (DAT_0901f2 + 1U == (ushort)(prog_mon_rom_regions != -1) && prog_mon_rom_regions == -1) {
    DAT_00cf01 = 2;
  }
  else {
    DAT_00e7b0 = prog_mon_rom_regions;
    DAT_00e7b2 = DAT_0901f2;
    v_l2_romtest_sum = 0xa5a5;
    DAT_00e7ae = 0xa5a5;
    DAT_00cf01 = 0;
    DAT_00e7b4 = 0;
    uVar1 = 0;
    do {
      DAT_00e7b4 = DAT_00e7b4 +
                   (*(short *)((uint3)(uVar1 << 3) + 0x901f4) -
                   *(short *)((uint3)(uVar1 << 3) + 0x901f0));
      uVar1 = uVar1 + 1;
    } while (uVar1 < 2);
    uVar1 = DAT_00e7b4 / 0x2d;
    if ((uVar1 & 1) == 0) {
      DAT_00e7b4 = uVar1 + 2;
    }
    else {
      DAT_00e7b4 = uVar1 + 1;
    }
  }
  if (sRam090202 + 1U != (ushort)(sRam090200 != -1) || sRam090200 != -1) {
    DAT_00e7be = sRam090200;
    DAT_00e7c0 = sRam090202;
    DAT_00e7ba = 0xa5a5;
    DAT_00e7bc = 0xa5a5;
    DAT_00cf03 = 0;
    DAT_00e7c2 = 0;
    uVar1 = 0;
    do {
      DAT_00e7c2 = DAT_00e7c2 +
                   (*(short *)((uint3)(uVar1 << 3) + 0x90204) -
                   *(short *)((uint3)(uVar1 << 3) + 0x90200));
      uVar1 = uVar1 + 1;
    } while (uVar1 < 2);
    uVar1 = DAT_00e7c2 / 0x2d;
    if ((uVar1 & 1) != 0) {
      DAT_00e7c2 = uVar1 + 1;
      return;
    }
    DAT_00e7c2 = uVar1 + 2;
    return;
  }
  DAT_00cf03 = 2;
  return;
}


/* ---- disassembly ----
09a9c2  bset 0xfd92.0xf
09a9c4  mov r12,0x81f0
09a9c8  mov r13,0x81f2
09a9cc  sub r12,#0xffff
09a9d0  subc r13,#0xffff
09a9d4  jmpr cc_EQ,0x09aa48
09a9d6  mov r12,0x81f0
09a9da  mov r13,0x81f2
09a9de  mov 0xe7b0,r12
09a9e2  mov 0xe7b2,r13
09a9e6  mov r14,#0xa5a5
09a9ea  mov r15,#0xa5a5
09a9ee  mov 0xe7ac,r14
09a9f2  mov 0xe7ae,r15
09a9f6  movb 0xcf01,0xff1c
09a9fa  mov 0xe7b4,0xff1c
09a9fe  mov r12,#0x0
09aa00  LAB_09aa00: mov r13,r12
09aa02  shl r13,#0x3
09aa04  mov r14,[r13+#0x81f4]
09aa08  mov r15,[r13+#0x81f6]
09aa0c  mov r15,[r13+#0x81f0]
09aa10  mov r1,[r13+#0x81f2]
09aa14  sub r14,r15
09aa16  add 0xe7b4,r14
09aa1a  add r12,#0x1
09aa1c  cmp r12,#0x2
09aa1e  jmpr cc_C,0x09aa00
09aa20  mov r12,0xe7b4
09aa24  mov r13,#0x2d
09aa28  mov 0xfe0e,r12
09aa2c  divu r13
09aa2e  mov 0xe7b4,0xfe0e
09aa32  mov r12,0xfe0e
09aa36  jnb r12.0x0,0x09aa40
09aa3a  sub 0xe7b4,0xff1e
09aa3e  jmpr cc_UC,0x09aa4e
09aa40  LAB_09aa40: mov r12,#0x2
09aa42  add 0xe7b4,r12
09aa46  jmpr cc_UC,0x09aa4e
09aa48  LAB_09aa48: movb RL1,#0x2
09aa4a  movb 0xcf01,RL1
09aa4e  LAB_09aa4e: mov r12,0x8200
09aa52  mov r13,0x8202
09aa56  sub r12,#0xffff
09aa5a  subc r13,#0xffff
09aa5e  jmpr cc_EQ,0x09aad2
09aa60  mov r12,0x8200
09aa64  mov r13,0x8202
09aa68  mov 0xe7be,r12
09aa6c  mov 0xe7c0,r13
09aa70  mov r14,#0xa5a5
09aa74  mov r15,#0xa5a5
09aa78  mov 0xe7ba,r14
09aa7c  mov 0xe7bc,r15
09aa80  movb 0xcf03,0xff1c
09aa84  mov 0xe7c2,0xff1c
09aa88  mov r12,#0x0
09aa8a  LAB_09aa8a: mov r13,r12
09aa8c  shl r13,#0x3
09aa8e  mov r14,[r13+#0x8204]
09aa92  mov r15,[r13+#0x8206]
09aa96  mov r15,[r13+#0x8200]
09aa9a  mov r1,[r13+#0x8202]
09aa9e  sub r14,r15
09aaa0  add 0xe7c2,r14
09aaa4  add r12,#0x1
09aaa6  cmp r12,#0x2
09aaa8  jmpr cc_C,0x09aa8a
09aaaa  mov r12,0xe7c2
09aaae  mov r13,#0x2d
09aab2  mov 0xfe0e,r12
09aab6  divu r13
09aab8  mov 0xe7c2,0xfe0e
09aabc  mov r12,0xfe0e
09aac0  jnb r12.0x0,0x09aaca
09aac4  sub 0xe7c2,0xff1e
09aac8  rets
09aaca  LAB_09aaca: mov r12,#0x2
09aacc  add 0xe7c2,r12
09aad0  rets
09aad2  LAB_09aad2: movb RL1,#0x2
09aad4  movb 0xcf03,RL1
09aad8  rets
*/
