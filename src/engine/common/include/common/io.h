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

#pragma once

#include "result.h"
#include <cstdio>
#include <string>

template<typename T>
using ResultIO = Result<T, const char*>;

class File {
  public:
    static constexpr i32 START = SEEK_SET;
    static constexpr i32 END = SEEK_END;
    static constexpr i32 CUR = SEEK_CUR;

    static ResultIO<File> open(const char* filename);
    ResultIO<size_t> read(void* buf, size_t size) const;
    ResultIO<size_t> readExact(void* buf, size_t size) const;
    ResultIO<u64> seek(i64 offset, i32 origin) const;
    const char* getName() const;

    File(File&& f) noexcept;
    ~File();

  private:
    explicit File(FILE* fp, const char* filename);
    FILE* fp{nullptr};
    std::string name{};
};

namespace io {
u16 swap16LE(u16 i);
i16 swap16LE(i16 i);
u32 swap32LE(u32 i);
i32 swap32LE(i32 i);
u64 swap64LE(u64 i);
i64 swap64LE(i64 i);
}
