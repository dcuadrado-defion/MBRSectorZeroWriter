
#include <Windows.h>
#include <iostream>
#include <array>

constexpr DWORD SECTOR_SIZE = 512;

int main()
{
    const wchar_t* ruta = L"\\\\.\\PhysicalDrive0";

    HANDLE hDisk = CreateFileW(
        ruta,
        GENERIC_READ | GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE,
        nullptr,
        OPEN_EXISTING,
        0,
        nullptr
    );

    if (hDisk == INVALID_HANDLE_VALUE)
    {
        std::cerr << "Error de apertura: "
                  << GetLastError() << std::endl;
        return 1;
    }

    std::array<BYTE, SECTOR_SIZE> sector{};

    // Datos de prueba.
    const char mensaje[] = "MBR de laboratorio";
    memcpy(sector.data(), mensaje, sizeof(mensaje));

    // Firma convencional del MBR.
    sector[510] = 0x55;
    sector[511] = 0xAA;

    LARGE_INTEGER posicion{};
    posicion.QuadPart = 0;

    // Posicionamiento en el sector 0.
    if (!SetFilePointerEx(
            hDisk, posicion, nullptr, FILE_BEGIN))
    {
        std::cerr << "Error de posicionamiento: "
                  << GetLastError() << std::endl;
        CloseHandle(hDisk);
        return 1;
    }

    DWORD escritos = 0;

    // Escritura del sector.
    if (!WriteFile(
            hDisk,
            sector.data(),
            SECTOR_SIZE,
            &escritos,
            nullptr) || escritos != SECTOR_SIZE)
    {
        std::cerr << "Error de escritura." << std::endl;
        CloseHandle(hDisk);
        return 1;
    }

    FlushFileBuffers(hDisk);

    // Regresar al sector 0.
    SetFilePointerEx(
        hDisk, posicion, nullptr, FILE_BEGIN);

    std::array<BYTE, SECTOR_SIZE> lectura{};
    DWORD leidos = 0;

    // Verificar el contenido escrito.
    if (ReadFile(
            hDisk,
            lectura.data(),
            SECTOR_SIZE,
            &leidos,
            nullptr) &&
        leidos == SECTOR_SIZE &&
        lectura == sector)
    {
        std::cout << "Sector 0 escrito y verificado."
                  << std::endl;
    }
    else
    {
        std::cerr << "Error de verificacion."
                  << std::endl;
    }

    CloseHandle(hDisk);
    return 0;
}
