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

#include "common/io.h"
#include "common/types.h"
#include <string_view>
#include <unordered_map>
#include <vector>

struct WadHeader {
    // The ASCII characters "IWAD" or "PWAD".
    char id[4];
    // Number of lumps in the WAD.
    i32 num_lumps;
    // Offset to the location of the directory.
    i32 dir_ofs;
};

struct WadLump {
    // Offset to the start of the lump's data in the WAD file.
    i32 ofs;
    // Size of the lump in bytes.
    i32 size;
    // Lump's name.
    // If less than 8 characters, then it is nul-terminated.
    char name[8];
};

struct WadDir {
    std::vector<WadLump> lumps{};
    std::unordered_map<std::string_view, i32> lump_map{};
};

class WadFile {
  public:
    static ResultIO<WadFile> open(const char* filename);

    WadFile(File&& file, WadDir&& dir)
        : file{std::move(file)}
        , dir{std::move(dir)} {
    }

  private:
    File file;
    WadDir dir;
};
