# Copies every non-system MinGW/Qt DLL required by the app and its plugins.
# Invoked as: cmake -DAPP_DIR=... -DMINGW_BIN=... -DOBJDUMP=... -P this file

cmake_minimum_required(VERSION 3.16)
cmake_policy(SET CMP0057 NEW)

if(NOT APP_DIR OR NOT MINGW_BIN)
    message(FATAL_ERROR "DeployWindowsRuntime.cmake requires APP_DIR and MINGW_BIN")
endif()

if(NOT OBJDUMP)
    find_program(OBJDUMP NAMES objdump objdump.exe HINTS "${MINGW_BIN}")
endif()

if(NOT OBJDUMP)
    message(FATAL_ERROR "objdump was not found; cannot resolve runtime DLLs")
endif()

set(_system_dlls
    kernel32.dll user32.dll gdi32.dll gdiplus.dll shell32.dll shlwapi.dll shcore.dll
    advapi32.dll ole32.dll oleaut32.dll oleacc.dll ntdll.dll msvcrt.dll ucrtbase.dll
    comdlg32.dll comctl32.dll winmm.dll ws2_32.dll wsock32.dll wininet.dll winhttp.dll
    imm32.dll uxtheme.dll dwmapi.dll d3d9.dll d3d11.dll d3d12.dll dxgi.dll dwrite.dll
    usp10.dll version.dll setupapi.dll wtsapi32.dll crypt32.dll bcrypt.dll ncrypt.dll
    secur32.dll sspicli.dll winspool.drv opengl32.dll glu32.dll iphlpapi.dll dnsapi.dll
    netapi32.dll userenv.dll powrprof.dll cfgmgr32.dll authz.dll credui.dll dhcpcsvc.dll
    wldap32.dll normaliz.dll msimg32.dll urlmon.dll rpcrt4.dll mpr.dll netutils.dll
    samcli.dll cryptbase.dll bcryptprimitives.dll kernelbase.dll sechost.dll
    windows.storage.dll profapi.dll umpdc.dll mswsock.dll
    api-ms-win-core-winrt-error-l1-1-1.dll
    api-ms-win-core-winrt-l1-1-0.dll
    api-ms-win-core-winrt-string-l1-1-0.dll
    api-ms-win-core-synch-l1-2-0.dll
)

function(is_system_dll name result_var)
    string(TOLOWER "${name}" _lower)
    if(_lower IN_LIST _system_dlls)
        set(${result_var} TRUE PARENT_SCOPE)
    elseif(_lower MATCHES "^api-ms-win-")
        set(${result_var} TRUE PARENT_SCOPE)
    elseif(_lower MATCHES "^ext-ms-")
        set(${result_var} TRUE PARENT_SCOPE)
    else()
        set(${result_var} FALSE PARENT_SCOPE)
    endif()
endfunction()

function(dll_imports binary result_var)
    execute_process(
        COMMAND "${OBJDUMP}" -p "${binary}"
        OUTPUT_VARIABLE _dump
        ERROR_QUIET
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    set(_names "")
    string(REGEX MATCHALL "DLL Name:[ \t]+[^\r\n]+" _matches "${_dump}")
    foreach(_match IN LISTS _matches)
        string(REGEX REPLACE "DLL Name:[ \t]+" "" _dll "${_match}")
        string(STRIP "${_dll}" _dll)
        list(APPEND _names "${_dll}")
    endforeach()
    set(${result_var} "${_names}" PARENT_SCOPE)
endfunction()

set(_queue "")
file(GLOB_RECURSE _binaries "${APP_DIR}/*.exe" "${APP_DIR}/*.dll")
list(APPEND _queue ${_binaries})

set(_copied "")
set(_missing "")
set(_visited "")

while(_queue)
    list(POP_FRONT _queue _current)
    dll_imports("${_current}" _imports)
    foreach(_dll IN LISTS _imports)
        is_system_dll("${_dll}" _skip)
        if(_skip)
            continue()
        endif()
        string(TOLOWER "${_dll}" _key)
        if(_key IN_LIST _visited)
            continue()
        endif()
        list(APPEND _visited "${_key}")

        set(_already "${APP_DIR}/${_dll}")
        if(EXISTS "${_already}")
            list(APPEND _queue "${_already}")
            continue()
        endif()

        set(_src "${MINGW_BIN}/${_dll}")
        if(EXISTS "${_src}")
            file(COPY "${_src}" DESTINATION "${APP_DIR}")
            list(APPEND _copied "${_dll}")
            list(APPEND _queue "${APP_DIR}/${_dll}")
        else()
            list(APPEND _missing "${_dll}")
        endif()
    endforeach()
endwhile()

if(_copied)
    list(SORT _copied)
    list(REMOVE_DUPLICATES _copied)
    string(REPLACE ";" ", " _copied_txt "${_copied}")
    message(STATUS "Deployed runtime DLLs: ${_copied_txt}")
endif()

if(_missing)
    list(SORT _missing)
    list(REMOVE_DUPLICATES _missing)
    string(REPLACE ";" ", " _missing_txt "${_missing}")
    message(WARNING "Unresolved non-system DLLs: ${_missing_txt}")
endif()
