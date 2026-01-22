# VisualizadorDICOM (Qt + C++)

Aplicação desktop em C++/Qt Widgets para visualização de imagens DICOM (.dcm) utilizando DCMTK.

## Funcionalidades
- Seleção de arquivo .dcm via diálogo de arquivo
- Leitura do DICOM com DCMTK
- Exibição da imagem em escala de cinza (8 bits) em um QLabel
- Tratamento de erro para arquivos inválidos/corrompidos

## Tecnologias
- C++17
- Qt 6 (Widgets)
- DCMTK
- CMake

## Build (Windows - recomendado: MSVC + vcpkg)
> O caminho mais simples e reproduzível no Windows é MSVC + vcpkg.

1) Instale Qt 6 com suporte a **MSVC 2022 64-bit**  
2) Instale **Visual Studio Build Tools 2022** com:
   - Desktop development with C++
   - MSVC v143
   - Windows 10 SDK
   - CMake tools

3) Instale o vcpkg e o DCMTK:
```bat
git clone https://github.com/microsoft/vcpkg
cd vcpkg
bootstrap-vcpkg.bat
vcpkg install dcmtk:x64-windows
