#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <iostream>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <elf.h>


int main()
{
  const char *filename = "shared-linux.so";
  int fd = open(filename, O_RDONLY);
  if (fd == -1)
  {
    std::cerr << "Failed to open file." << std::endl;
    return 1;
  }
  std::cout << "File opened successfully." << std::endl;

  struct stat sb;
  if (fstat(fd, &sb) == -1)
  {
    std::cerr << "Failed to get file size." << std::endl;
    close(fd);
    return 1;
  }
  std::cout << "File size: " << sb.st_size << " bytes." << std::endl;

  size_t filesize = sb.st_size;
  void *filedata = mmap(nullptr, filesize, PROT_READ | PROT_EXEC | PROT_WRITE, MAP_PRIVATE, fd, 0);
  if (filedata == MAP_FAILED)
  {
    std::cerr << "Failed to mmap file: " << strerror(errno) << std::endl;
    close(fd);
    return 1;
  }
  std::cout << "File memory-mapped successfully." << std::endl;

  Elf64_Ehdr *ehdr = reinterpret_cast<Elf64_Ehdr *>(filedata);
  std::cout << "ELF Header:" << std::endl;
  std::cout << "  e_ident: ";
  for (int i = 0; i < EI_NIDENT; ++i)
  {
    std::cout << std::hex << static_cast<int>(ehdr->e_ident[i]) << " " << std::dec;
  }
  std::cout << std::endl;
  std::cout << "  e_type:      " << ehdr->e_type << std::endl;
  std::cout << "  e_machine:   " << ehdr->e_machine << std::endl;
  std::cout << "  e_version:   " << ehdr->e_version << std::endl;
  std::cout << "  e_entry:     0x" << std::hex << ehdr->e_entry << std::dec << std::endl;
  std::cout << "  e_phoff:     " << ehdr->e_phoff << std::endl;
  std::cout << "  e_shoff:     " << ehdr->e_shoff << std::endl;
  std::cout << "  e_flags:     " << ehdr->e_flags << std::endl;
  std::cout << "  e_ehsize:    " << ehdr->e_ehsize << std::endl;
  std::cout << "  e_phentsize: " << ehdr->e_phentsize << std::endl;
  std::cout << "  e_phnum:     " << ehdr->e_phnum << std::endl;
  std::cout << "  e_shentsize: " << ehdr->e_shentsize << std::endl;
  std::cout << "  e_shnum:     " << ehdr->e_shnum << std::endl;
  std::cout << "  e_shstrndx:  " << ehdr->e_shstrndx << std::endl;

  Elf64_Phdr *phdr = reinterpret_cast<Elf64_Phdr *>(
      reinterpret_cast<unsigned char *>(filedata) + ehdr->e_phoff);
  std::cout << "Program Headers:" << std::endl;
  for (int i = 0; i < ehdr->e_phnum; ++i)
  {
    std::cout << "  Program Header " << i << ":" << std::endl;
    std::cout << "    p_type:   " << phdr[i].p_type
              << " (hex: 0x" << std::hex << phdr[i].p_type << std::dec << ")" << std::endl;
    std::cout << "    p_offset: " << phdr[i].p_offset << std::endl;
    std::cout << "    p_vaddr: 0x" << std::hex << phdr[i].p_vaddr << std::dec << std::endl;
    std::cout << "    p_paddr: 0x" << std::hex << phdr[i].p_paddr << std::dec << std::endl;
    std::cout << "    p_filesz: " << phdr[i].p_filesz << std::endl;
    std::cout << "    p_memsz:  " << phdr[i].p_memsz << std::endl;
    std::cout << "    p_flags:  " << phdr[i].p_flags << std::endl;
    std::cout << "    p_align:  " << phdr[i].p_align << std::endl;
  }

  size_t sum_offset = 0;

  Elf64_Shdr *shdr = reinterpret_cast<Elf64_Shdr *>(
      reinterpret_cast<unsigned char *>(filedata) + ehdr->e_shoff);
  std::cout << "Section Headers:" << std::endl;
  for (int i = 0; i < ehdr->e_shnum; ++i)
  {
    std::cout << "  Section Header " << i << ":" << std::endl;
    std::cout << "    sh_name:      " << shdr[i].sh_name << std::endl;
    std::cout << "    sh_type:      " << shdr[i].sh_type
              << " (hex: 0x" << std::hex << shdr[i].sh_type << std::dec << ")" << std::endl;
    std::cout << "    sh_flags:     " << shdr[i].sh_flags << std::endl;
    std::cout << "    sh_addr: 0x" << std::hex << shdr[i].sh_addr << std::dec << std::endl;
    std::cout << "    sh_offset:    0x" << std::hex << shdr[i].sh_offset << std::dec << std::endl;
    std::cout << "    sh_size:      " << shdr[i].sh_size << std::endl;
    std::cout << "    sh_link:     " << shdr[i].sh_link << std::endl;
    std::cout << "    sh_info:      " << shdr[i].sh_info << std::endl;
    std::cout << "    sh_addralign: " << shdr[i].sh_addralign << std::endl;
    std::cout << "    sh_entsize:   " << shdr[i].sh_entsize << std::endl;

    if (shdr[i].sh_type == SHT_SYMTAB)
    {
      std::cout << "    (This is a symbol table)" << std::endl;

      Elf64_Sym *symtab = reinterpret_cast<Elf64_Sym *>(
          reinterpret_cast<unsigned char *>(filedata) + shdr[i].sh_offset);
      int num_symbols = shdr[i].sh_size / sizeof(Elf64_Sym);
      std::cout << "    Number of symbols: " << num_symbols << std::endl;
      for (int j = 0; j < num_symbols; ++j)
      {
        std::cout << "      Symbol " << j << ":" << std::endl;
        std::cout << "        st_name:  " << symtab[j].st_name << std::endl;
        std::cout << "        st_info:  " << static_cast<int>(symtab[j].st_info)
                  << " (bind: " << ELF64_ST_BIND(symtab[j].st_info)
                  << ", type: " << ELF64_ST_TYPE(symtab[j].st_info) << ")" << std::endl;
        std::cout << "        st_other: " << static_cast<int>(symtab[j].st_other) << std::endl;
        std::cout << "        st_shndx: " << symtab[j].st_shndx << std::endl;
        std::cout << "        st_value: 0x" << std::hex << symtab[j].st_value << std::dec << std::endl;
        std::cout << "        st_size:  " << symtab[j].st_size << std::endl;

        const char *strtab = nullptr;

        if (shdr[shdr[i].sh_link].sh_type == SHT_STRTAB)
        {
          strtab = reinterpret_cast<const char *>(filedata) + shdr[shdr[i].sh_link].sh_offset;
          std::cout << "        st_name string: " << (strtab + symtab[j].st_name) << std::endl;
        }

        if ((strtab + symtab[j].st_name) == std::string("sum"))
        {
          std::cout << "Found symbol 'sum' at address 0x" << std::hex << symtab[j].st_value << std::dec << std::endl;

          size_t symbol_offset = symtab[j].st_value;
          for (int k = 0; k < ehdr->e_phnum; ++k)
          {
            if (phdr[k].p_type == PT_LOAD)
            {
              if (symbol_offset >= phdr[k].p_vaddr &&
                  symbol_offset < phdr[k].p_vaddr + phdr[k].p_memsz)
              {
                size_t file_offset = phdr[k].p_offset + (symbol_offset - phdr[k].p_vaddr);
                sum_offset = file_offset;
                std::cout << "Symbol 'sum' file offset: 0x" << std::hex << file_offset << std::dec << std::endl;
                std::cout << "Symbol 'sum' is in segment " << k << std::endl;
                std::cout << "Segment " << k << " details:" << std::endl;
                std::cout << "  p_type:   " << phdr[k].p_type
                          << " (hex: 0x" << std::hex << phdr[k].p_type << std::dec << ")" << std::endl;
                std::cout << "  p_offset: " << phdr[k].p_offset << std::endl;
                std::cout << "  p_vaddr: 0x" << std::hex << phdr[k].p_vaddr << std::dec << std::endl;
                std::cout << "  p_paddr: 0x" << std::hex << phdr[k].p_paddr << std::dec << std::endl;
                std::cout << "  p_filesz: " << phdr[k].p_filesz << std::endl;
                std::cout << "  p_memsz:  " << phdr[k].p_memsz << std::endl;
                std::cout << "  p_flags:  " << phdr[k].p_flags << std::endl;
                std::cout << "  p_align:  " << phdr[k].p_align << std::endl;
                break;
              }
            }
          }
        }
      }
    }
  }
  
  typedef int (*func_ptr)(int, int);
  
  func_ptr sum = reinterpret_cast<func_ptr>(reinterpret_cast<uint8_t *>(filedata) + sum_offset);
  std::cout << "Function 'sum' address: " << reinterpret_cast<void*>(sum) << std::endl;
  
  int result = sum(2, 3);
  std::cout << "Result of function call: " << result << std::endl;

  munmap(filedata, filesize);
  close(fd);

  return 0;
}
