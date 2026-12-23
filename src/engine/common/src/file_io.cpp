/*
 * Copyright (C) Henrique Barateli, <henriquejb194@gmail.com>, et al.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 *
 * See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
 */

#include "common/io.h"
#include "common/host.h"
#include <cstring>
#include <utility>
#include <SDL2/SDL_endian.h>

#define IO_ERROR(fmt, ...)                                                     \
    Err{Host::va(fmt ": %s" __VA_OPT__(, ) __VA_ARGS__, std::strerror(errno))}

ResultIO<File> File::open(const char* filename) {
    FILE* fp = std::fopen(filename, "rb");
    if (!fp) {
        return IO_ERROR("Failed to open file \"%s\"", filename);
    }
    return File{fp, filename};
}

ResultIO<size_t> File::read(void* buf, size_t size) const {
    if (!fp) {
        return Err{"Attempted to read from moved file"};
    }
    if (!buf) {
        return Err{"Attempted to read into NULL buffer"};
    }
    size_t n = std::fread(buf, 1, size, fp);
    if (std::ferror(fp)) {
        return IO_ERROR("Failed to read from file \"%s\"", getName());
    }
    return n;
}

ResultIO<size_t> File::readExact(void* buf, size_t size) const {
    auto result = read(buf, size);
    if (result && *result != size) {
        return Err{Host::va("Unexpected end of file \"%s\": expected %zu bytes, got %zu",
            getName(), size, *result)};
    }
    return result;
}

ResultIO<u64> File::seek(i64 offset, i32 origin) const {
    if (!fp) {
        return Err{"Attempted to seek from moved file"};
    }
    if (std::fseek(fp, (long) offset, origin)) {
        return IO_ERROR("Failed to seek from file \"%s\"", getName());
    }
    long pos = std::ftell(fp);
    if (pos < 0) {
        return IO_ERROR("Failed to get position from file \"%s\"", getName());
    }
    return pos;
}

const char* File::getName() const {
    return name.c_str();
}

File::File(FILE* fp, const char* filename)
    : fp{fp}
    , name{filename} {
}

File::File(File&& f) noexcept {
    this->fp = f.fp;
    this->name = std::move(f.name);
    f.fp = nullptr;
}

File::~File() {
    if (fp) {
        std::fclose(fp);
        fp = nullptr;
    }
}

namespace io {
u16 swap16LE(u16 i) {
    return SDL_SwapLE16(i);
}

i16 swap16LE(i16 i) {
    return (i16) swap16LE((u16) i);
}

u32 swap32LE(u32 i) {
    return SDL_SwapLE32(i);
}

i32 swap32LE(i32 i) {
    return (i32) swap32LE((u32) i);
}

u64 swap64LE(u64 i) {
    return SDL_SwapLE64(i);
}

i64 swap64LE(i64 i) {
    return (i64) swap64LE((u64) i);
}
}
