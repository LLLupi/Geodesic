#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <inttypes.h>
#include <stdlib.h>
int main(int argc, char *argv[])
{
    uint8_t memory[65536] = {0};
    //uint64_t x[31] = {0}; only enable when testing
    uint64_t pc = 0; 
    uint32_t opcode = 0;  
    size_t memory_size = sizeof memory;
    //uint8_t nzcv = 0; only enable when testing
    uint8_t rd;
    uint8_t rn;
    uint8_t rt;
    uint8_t rm;
    uint8_t immlo;
    uint64_t immhi;
    uint32_t imm12;
    uint64_t imm14;
    uint64_t imm16;
    uint64_t imm19;
    uint64_t imm26;
    uint8_t sh;

    if (memory_size < 4)
    {
        printf("Memory error, Insuficent memory. You need at least 4 bytes.\n");
        return 1;
    }

    if (argc < 3)
    {
        printf("How to use:\n");
        printf("geodesic rom.bin output.c\n");
        return 2;
    }

    else
    {
        FILE *rom = fopen(argv[1], "rb");
        size_t rom_size = fread(&memory[pc], 1, memory_size - pc, rom);
        fclose(rom);
        FILE *location = fopen(argv[2], "w");

        fprintf(location,"#include <stdint.h>\n");
        fprintf(location,"#include <stddef.h>\n");
        fprintf(location,"#include <stdio.h>\n\n");

        
        fprintf(location,"int main(void)\n");
        fprintf(location,"{\n"); //main start bracket
        
        
        fprintf(location,"uint8_t memory[65536] = {0};\n");
        fprintf(location,"uint64_t x[33] = {0};\n");
        fprintf(location,"size_t memory_size = sizeof memory;\n");
        fprintf(location,"uint8_t nzcv = 0;\n");
        fprintf(location,"uint64_t v = 0;\n\n"); // used for jump instruction (future add)
        fprintf(location,"goto HLJ_0x%" PRIX64 ";\n",pc);
        fprintf(location,"jump:\n");
        fprintf(location,"switch (v)\n");
        fprintf(location,"{\n"); //switch start bracket
        for (uint64_t i = pc; i < rom_size; i = i + 4)
        {
            fprintf(location,"case 0x%" PRIX64 ":\n",i);
            fprintf(location,"goto HLJ_0x%" PRIX64 ";\n",i);
        }
        fprintf(location,"default:\n");
        fprintf(location, "printf(\"Error: illegal/Wrong memory access (1)\\n\");\n");
        fprintf(location,"return 1;\n");
        fprintf(location,"}\n\n"); //switch end bracket
        


        
        uint64_t start = pc;
        for (int i = pc; i - start < rom_size; i = i + 4)
        {
        opcode = memory[pc] | memory[pc + 1] << 8 | memory[pc + 2] << 16 | (uint32_t)memory[pc + 3] << 24;
        
        switch (opcode)
        {
            case 0xD503201F: 
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            fprintf(location,"}\n"); //HLJ end bracket
            goto sum;
            break;
            }
            case 0xD500401F:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            fprintf(location,"nzcv = nzcv ^ 2;\n");
            fprintf(location,"}\n"); //HLJ end bracket
            goto sum;
            break;
            }
        }
        switch (opcode & 0xFFFFFC1F)
        {
            case 0xD61F0000: 
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket

            rn = (opcode >> 5) & 0x1F;
    
            if (rn != 31)
            {
                fprintf(location,"v = x[%u];\n",rn);
                fprintf(location,"goto jump;\n");
            }
            else
            {
                fprintf(location,"goto HLJ_0x0;\n");
            }

            fprintf(location,"}\n"); //HLJ end bracket

            goto sum;
            break;
            }
            case 0xD65F0000: 
            {

            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket

            rn = (opcode >> 5) & 0x1F;
            
            if (rn != 31)
            {
                fprintf(location,"v = x[%u];\n",rn);
                fprintf(location,"goto jump;\n");
            }
            else
            {
                fprintf(location,"goto HLJ_0x0;\n");
            }
            fprintf(location,"}\n"); //HLJ end bracket
            
            goto sum;
            break;
            }
            
            case 0xD63F0000: 
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket

            rn = (opcode >> 5) & 0x1F;
    
            if (rn != 31)
            {
                fprintf(location,"v = x[%u];\n",rn);
                fprintf(location,"x[30] = 0x%" PRIX64 ";\n",(pc + 4));
                fprintf(location,"goto jump;\n");
            }
            else
            {
                fprintf(location,"x[30] = 0x%" PRIX64 ";\n",(pc + 4));
                fprintf(location,"goto HLJ_0x0;\n");
            }

            fprintf(location,"}\n"); //HLJ end bracket

            goto sum;
            break;
            }

        }
        switch (opcode & 0xFFE0FC00)
        {
            case 0x9AC02000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            rd = opcode & 0x1F;
            if (rd != 31)
            {
            rm = opcode & 0x001F;
            rn = (opcode >> 5) & 0x1F;
            if (rm == 31)
            {
                rm = 32;
            }

            if (rn == 31)
            {
                rn = 32;
            }
            
            fprintf(location,"x[%u] = x[%u] << %u;\n",rd,rn,(rm & 0x3F));
            }
            fprintf(location,"}\n"); //HLJ end bracket
            goto sum;
            break;
            }

            case 0x1AC02000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            rd = opcode & 0x1F;
            if (rd != 31)
            {
            rm = opcode & 0x001F;
            rn = (opcode >> 5) & 0x1F;
            if (rm == 31)
            {
                rm = 32;
            }
            
            if (rn == 31)
            {
                rn = 32;
            }
            fprintf(location,"uint32_t result = x[%u] << %u;\n",rn,(rm & 0x1F));
            fprintf(location,"x[%u] = result;\n",rd);
            }
            fprintf(location,"}\n"); //HLJ end bracket
            goto sum;
            break;
            }
        }

        switch (opcode & 0xFF800000)
        {
            case 0x91000000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            rd = opcode & 0x1F;
            rn = (opcode >> 5) & 0x1F;
            sh = (opcode >> 22) & 0x1;
            imm12 = (opcode >> 10) & 0xFFF;
            if (sh == 0x1)
            {
                imm12 = imm12 << 12;
            }
            fprintf(location,"x[%u] = x[%u] + %u;\n",rd,rn,imm12);
            fprintf(location,"}\n"); //HLJ end bracket
            goto sum;
            break;
            
            }
            
            case 0xD1000000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            rd = opcode & 0x1F;
            rn = (opcode >> 5) & 0x1F;
            sh = (opcode >> 22) & 0x1;
            imm12 = (opcode >> 10) & 0xFFF;
            if (sh == 0x1)
            {
                imm12 = imm12 << 12;
            }
            fprintf(location,"x[%u] = x[%u] - %u;\n",rd,rn,imm12);
            fprintf(location,"}\n"); //HLJ end bracket
            goto sum;
            break;
            }
            
            case 0x11000000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            rd = opcode & 0x1F;
            rn = (opcode >> 5) & 0x1F;
            sh = (opcode >> 22) & 0x1;
            imm12 = (opcode >> 10) & 0xFFF;
            if (sh == 0x1)
            {
                imm12 = imm12 << 12;
            }
            
            fprintf(location,"uint32_t result = (uint32_t)x[%u] + %u;\n",rn,imm12);
            fprintf(location,"x[%u] = result;\n",rd);
            fprintf(location,"}\n"); //HLJ end bracket
            goto sum;
            break;
            }

            case 0x51000000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            rd = opcode & 0x1F;
            rn = (opcode >> 5) & 0x1F;
            sh = (opcode >> 22) & 0x1;
            imm12 = (opcode >> 10) & 0xFFF;
            if (sh == 0x1)
            {
                imm12 = imm12 << 12;
            }
            
            fprintf(location,"uint32_t result = (uint32_t)x[%u] - %u;\n",rn,imm12);
            fprintf(location,"x[%u] = result;\n",rd);
            fprintf(location,"}\n"); //HLJ end bracket
            goto sum;
            break;
            }

            case 0xB1000000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            rd = opcode & 0x1F;
            rn = (opcode >> 5) & 0x1F;
            sh = (opcode >> 22) & 0x1;
            imm12 = (opcode >> 10) & 0xFFF;
            if (sh == 0x1)
            {
                imm12 = imm12 << 12;
            }
            fprintf(location,"uint64_t result = x[%u] + %u;\n",rn,imm12);
            fprintf(location,"nzcv = (~x[%u] & result) >> 63 | (result < %u) << 1 | (result == 0) << 2 | (result >> 63) << 3;\n",rn,imm12);
            
            if (rd != 31)
            {
            fprintf(location,"x[%u] = result;\n",rd);
            }
            
            fprintf(location,"}\n"); //HLJ end bracket
            goto sum;
            break;
            }
            
            case 0xD2800000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            
            rd = opcode & 0x1F;
            if (rd != 31)
            {
            imm16 = (opcode & 0x001FFFE0) >> 5;
            uint8_t hw = (opcode & 0x00600000) >> 21;
            imm16 = imm16 << (hw * 16);
            
            fprintf(location, "x[%u] = 0x%" PRIX64 "ULL;\n", rd, imm16);
            }
            fprintf(location,"}\n"); //HLJ end bracket
            goto sum;
            break;
            }
            case 0x52800000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            
            uint8_t hw = (opcode & 0x00600000) >> 21;
            rd = opcode & 0x1F;
            if (hw < 2 && rd != 31)
            {
            imm16 = (opcode & 0x001FFFE0) >> 5;
            imm16 = imm16 << (hw * 16);
            
            fprintf(location, "x[%u] = 0x%" PRIX64 "ULL;\n", rd, imm16);
            }
            
            fprintf(location,"}\n"); //HLJ end bracket
            goto sum;
            break;
            }

            case 0x92800000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            
            rd = opcode & 0x1F;
            if (rd != 31)
            {
            imm16 = (opcode & 0x001FFFE0) >> 5;
            uint8_t hw = (opcode & 0x00600000) >> 21;
            imm16 = ~(imm16 << (hw * 16));
            
            fprintf(location, "x[%u] = 0x%" PRIX64 "ULL;\n", rd, imm16);
            }
            fprintf(location,"}\n"); //HLJ end bracket
            goto sum;
            break;
            }

            case 0x12800000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            
            rd = opcode & 0x1F;
            uint8_t hw = (opcode & 0x00600000) >> 21;
            if (rd != 31 && hw < 2)
            {
            imm16 = (opcode & 0x001FFFE0) >> 5;
            imm16 = (uint32_t)~(imm16 << (hw * 16));
            
            fprintf(location, "x[%u] = 0x%" PRIX64 "ULL;\n", rd, imm16);
            }
            fprintf(location,"}\n"); //HLJ end bracket
            goto sum;
            break;
            }
            

            case 0x31000000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            rd = opcode & 0x1F;
            rn = (opcode >> 5) & 0x1F;
            sh = (opcode >> 22) & 0x1;
            imm12 = (opcode >> 10) & 0xFFF;
            if (sh == 0x1)
            {
                imm12 = imm12 << 12;
            }
            fprintf(location,"uint32_t result = (uint32_t)x[%u] + %u;\n",rn,imm12);
            fprintf(location,"nzcv = (~x[%u] & result) >> 31 | (result < %u) << 1 | (result == 0) << 2 | (result >> 31) << 3;\n",rn,imm12);
            if (rd != 31)
            {
            fprintf(location,"x[%u] = result;\n",rd);
            }
            fprintf(location,"}\n"); //HLJ end bracket
            goto sum;
            break;
            }     
            
            case 0xF2800000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            
            rd = opcode & 0x1F;
            if (rd != 31)
            {
            imm16 = (opcode & 0x001FFFE0) >> 5;
            uint8_t hw = (opcode & 0x00600000) >> 21;
            fprintf(location, "x[%u] = (x[%u] & ~(0xFFFFULL << (%u))) | 0x%"PRIX64 "ULL;\n",rd,rd,(hw * 16),(imm16 << (hw * 16)));
            }
            fprintf(location,"}\n"); //HLJ end bracket
            goto sum;
            break;
            }  
            
            case 0x72800000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket

            uint8_t hw = (opcode & 0x00600000) >> 21;
            rd = opcode & 0x1F;
            if (hw < 2 && rd != 31)
            {
            imm16 = (opcode & 0x001FFFE0) >> 5;
            fprintf(location, "uint32_t result = (x[%u] & ~(0xFFFFULL << (%u))) | 0x%"PRIX64 "ULL;\n",rd,(unsigned)(hw * 16),(imm16 << (hw * 16)));
            fprintf(location,"x[%u] = result;\n",rd);
            }
            fprintf(location,"}\n"); //HLJ end bracket
            goto sum;
            break;
            }      
        }
        switch (opcode & 0xFF000000)
        {
            case 0xB4000000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            rt = opcode & 0x1F;
            imm19 = ((opcode & 0x00FFFFE0) >> 5);
            uint8_t digit = imm19 >> 18;

            if (digit == 1)
            {
                imm19 = imm19 | 0xFFFFFFFFFFF80000;
            }
            imm19 = (imm19 * 4) + pc;
            if (rt != 31)
            {
            fprintf(location,"if (x[%u] == 0)\n",rt);
            fprintf(location,"{\n"); //if start bracket
            
            fprintf(location,"goto HLJ_0x%" PRIX64 ";\n",imm19);
            
            fprintf(location,"}\n"); //if end bracket
            }
            
            else
            {
                fprintf(location,"goto HLJ_0x%" PRIX64 ";\n",imm19);
            }
            
            fprintf(location,"}\n"); //HLJ end bracket

            goto sum;
            break;
            }
            
            case 0x34000000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket

            imm19 = ((opcode & 0x00FFFFE0) >> 5);
            uint8_t digit = imm19 >> 18;
            rt = opcode & 0x1F;

            if (digit == 1)
            {
                imm19 = imm19 | 0xFFFFFFFFFFF80000;
            }
            imm19 = (imm19 * 4) + pc;

            if (rt != 31)
            {
            fprintf(location,"if ((uint32_t)x[%u] == 0)\n",rt);
            fprintf(location,"{\n"); //if start bracket
            
            fprintf(location,"goto HLJ_0x%" PRIX64 ";\n",imm19);
            
            fprintf(location,"}\n"); //if end bracket
            }
            
            else
            {
                fprintf(location,"goto HLJ_0x%" PRIX64 ";\n",imm19);
            }
            
            fprintf(location,"}\n"); //HLJ end bracket

            goto sum;
            break;
            }

            case 0xB5000000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            rt = opcode & 0x1F;
            imm19 = ((opcode & 0x00FFFFE0) >> 5);
            uint8_t digit = imm19 >> 18;

            if (digit == 1)
            {
                imm19 = imm19 | 0xFFFFFFFFFFF80000;
            }
            
            imm19 = (imm19 * 4) + pc;

            if (rt != 31)
            {
            fprintf(location,"if (x[%u] != 0)\n",rt);
            fprintf(location,"{\n"); //if start bracket
            
            fprintf(location,"goto HLJ_0x%" PRIX64 ";\n",imm19);
            
            fprintf(location,"}\n"); //if end bracket
            }
            fprintf(location,"}\n"); //HLJ end bracket

            goto sum;
            break;
            }

            case 0x35000000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket

            imm19 = ((opcode & 0x00FFFFE0) >> 5);
            uint8_t digit = imm19 >> 18;
            rt = opcode & 0x1F;

            if (digit == 1)
            {
                imm19 = imm19 | 0xFFFFFFFFFFF80000;
            }
            imm19 = (imm19 * 4) + pc;

            if (rt != 31)

            {
            fprintf(location,"if ((uint32_t)x[%u] != 0)\n",rt);
            fprintf(location,"{\n"); //if start bracket
            
            fprintf(location,"goto HLJ_0x%" PRIX64 ";\n",imm19);
            
            fprintf(location,"}\n"); //if end bracket
            }
            
            fprintf(location,"}\n"); //HLJ end bracket

            goto sum;
            break;
            }

            case 0xB6000000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            uint8_t b5 = 1;
            imm14 = (opcode >> 5) & 0x3FFF;
            uint8_t b40 = (opcode >> 19) & 0x1F;
            uint8_t digit = imm14 >> 13;
            rt = opcode & 0x1F;

            if (digit == 1)
            {
                imm14 |= 0xFFFFFFFFFFFFC000;
            }
            imm14 = (imm14 * 4) + pc;

            uint8_t selbit = (b40 | (b5 << 5));
            if (rt != 31)
            {
            fprintf(location,"if (((x[%u] >> %u) & 1) == 0)\n",rt,selbit);
            fprintf(location,"{\n"); //if start bracket
            
            fprintf(location,"goto HLJ_0x%" PRIX64 ";\n",imm14);
            
            fprintf(location,"}\n"); //if end bracket
            }
            else
            {
              fprintf(location,"goto HLJ_0x%" PRIX64 ";\n",imm14);
            }
            fprintf(location,"}\n"); //HLJ end bracket
            goto sum;
            break;
            }
            
            case 0x36000000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            uint8_t b5 = 0;
            imm14 = (opcode >> 5) & 0x3FFF;
            uint8_t b40 = (opcode >> 19) & 0x1F;
            uint8_t digit = imm14 >> 13;
            rt = opcode & 0x1F;

            if (digit == 1)
            {
                imm14 |= 0xFFFFFFFFFFFFC000;
            }
            imm14 = (imm14 * 4) + pc;

            uint8_t selbit = (b40 | (b5 << 5));

            if (rt != 31)
            {
            fprintf(location,"if (((x[%u] >> %u ) & 1) == 0)\n",rt,selbit);
            fprintf(location,"{\n"); //if start bracket
            
            fprintf(location,"goto HLJ_0x%" PRIX64 ";\n",imm14);
            
            fprintf(location,"}\n"); //if end bracket
            }
            else
            {
              fprintf(location,"goto HLJ_0x%" PRIX64 ";\n",imm14);
            }
            fprintf(location,"}\n"); //HLJ end bracket
            goto sum;
            break;
            }
            
            case 0x37000000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            uint8_t b5 = 0;
            imm14 = (opcode >> 5) & 0x3FFF;
            uint8_t b40 = (opcode >> 19) & 0x1F;
            uint8_t digit = imm14 >> 13;
            rt = opcode & 0x1F;

            if (digit == 1)
            {
                imm14 |= 0xFFFFFFFFFFFFC000;
            }
            imm14 = (imm14 * 4) + pc;

            uint8_t selbit = b40 | (b5 << 5);

            if (rt != 31)
            {
            fprintf(location,"if (((x[%u] >> %u ) & 1) == 1)\n",rt,selbit);
            fprintf(location,"{\n"); //if start bracket
            
            fprintf(location,"goto HLJ_0x%" PRIX64 ";\n",imm14);
            
            fprintf(location,"}\n"); //if end bracket
            }
            fprintf(location,"}\n"); //HLJ end bracket
            goto sum;
            break;
            }

            case 0xB7000000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            uint8_t b5 = 1;
            imm14 = (opcode >> 5) & 0x3FFF;
            uint8_t b40 = (opcode >> 19) & 0x1F;
            uint8_t digit = imm14 >> 13;
            rt = opcode & 0x1F;

            if (digit == 1)
            {
                imm14 |= 0xFFFFFFFFFFFFC000;
            }
            imm14 = (imm14 * 4) + pc;

            uint8_t selbit = b40 | (b5 << 5);
            if (rt != 31)
            {
            fprintf(location,"if (((x[%u] >> %u) & 1) == 1)\n",rt,selbit);
            fprintf(location,"{\n"); //if start bracket
            
            fprintf(location,"goto HLJ_0x%" PRIX64 ";\n",imm14);
            
            fprintf(location,"}\n"); //if end bracket
            }
            fprintf(location,"}\n"); //HLJ end bracket
            goto sum;
            break;
            }
        }
        switch (opcode & 0xFC000000)
        {
            case 0x14000000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            
            imm26 = opcode & 0x03FFFFFF;
            uint8_t digit = imm26 >> 25;
            if (digit == 1)
            {
                imm26 = imm26 | 0xFFFFFFFFFC000000;
            }

            imm26 = (imm26 * 4) + pc;

            fprintf(location,"goto HLJ_0x%" PRIX64 ";\n",imm26);
            fprintf(location,"}\n"); //HLJ end bracket

            goto sum;
            break;
            }
            case 0x94000000:
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            
            imm26 = opcode & 0x03FFFFFF;
            
            uint8_t digit = imm26 >> 25;
            if (digit == 1)
            {
                imm26 = imm26 | 0xFFFFFFFFFC000000;
            }

            imm26 = (imm26 * 4) + pc;
            fprintf(location,"x[30] = 0x%" PRIX64 ";\n",(pc + 4));
            fprintf(location,"goto HLJ_0x%" PRIX64 ";\n",imm26);
            fprintf(location,"}\n"); //HLJ end bracket

            goto sum;
            break;
            }
        }
        switch (opcode & 0x9F000000)
        {
            case 0x10000000: 
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            rd = opcode & 0x1F;
            if (rd != 31)
            { 
            immlo = (opcode & 0x60000000) >> 29;
            immhi = ((opcode & 0x00FFFFE0) >> 5) << 2;
            immhi = immhi | immlo;
            uint8_t digit = immhi >> 20;
            if (digit == 1)
            {
              immhi = immhi | 0xFFFFFFFFFFE00000;
            }
            immhi = immhi + pc;
            fprintf(location,"x[%u] = 0x%" PRIX64 ";\n",rd,immhi);
            }


            fprintf(location,"}\n"); //HLJ end bracket
            goto sum;
            break;
            }
            
            case 0x90000000: 
            {
            fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
            fprintf(location,"{\n"); //HLJ start bracket
            rd = opcode & 0x1F;
            if (rd != 31)
            { 
            uint64_t page = 0xFFFFFFFFFFFFF000 & pc;

            immlo = (opcode & 0x60000000) >> 29;
            immhi = ((opcode & 0x00FFFFE0) >> 5) << 2;
            immhi = immhi | immlo;
            uint8_t digit = immhi >> 20;
            if (digit == 1)
            {
              immhi = immhi | 0xFFFFFFFFFFE00000;
            }
            immhi = (immhi << 12) + page;
            fprintf(location,"x[%u] = 0x%" PRIX64 ";\n",rd,immhi);
            }


            fprintf(location,"}\n"); //HLJ end bracket
            goto sum;
            break;
            }
        }

        fprintf(location,"HLJ_0x%" PRIX64 ":\n",pc);
        fprintf(location,"{\n"); //HLJ start bracket
        fprintf(location,"}\n"); //HLJ end bracket

        sum:
        pc = pc + 4;
        }
        fprintf(location,"}\n"); //main end bracket
        return 0;
    }
}