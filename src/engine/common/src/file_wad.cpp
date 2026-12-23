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

#include "file_wad.h"
#include <utility>
#include <vector>

static ResultIO<WadHeader> parseHeader(File& wad);
static ResultIO<WadDir> parseDir(File& wad, WadHeader& h);
static std::string_view getName(WadLump& l);

ResultIO<WadFile> WadFile::open(const char* filename) {
    TRY(wad, File::open(filename));
    TRY(header, parseHeader(wad));
    TRY(dir, parseDir(wad, header));
    return WadFile{std::move(wad), std::move(dir)};
}

static ResultIO<WadHeader> parseHeader(File& wad) {
    WadHeader h{};
    TRY(wad.readExact(&h, sizeof(h)));
    std::string_view id{h.id, sizeof(h.id)};
    if (id != "IWAD" && id != "PWAD") {
        return Err{Host::va("WAD file \"%s\" contains invalid id", wad.getName())};
    }
    h.num_lumps = io::swap32LE(h.num_lumps);
    h.dir_ofs = io::swap32LE(h.dir_ofs);
    return h;
}

static ResultIO<WadDir> parseDir(File& wad, WadHeader& h) {
    WadDir dir{};
    dir.lumps.resize(h.num_lumps);
    dir.lump_map.reserve(h.num_lumps);

    size_t size_dir = sizeof(WadLump) * h.num_lumps;
    TRY(wad.seek(h.dir_ofs, File::START));
    TRY(wad.readExact(dir.lumps.data(), size_dir));

    for (i32 i = 0; i < h.num_lumps; i++) {
        WadLump& l = dir.lumps[i];
        std::string_view name{getName(l)};
        l.ofs = io::swap32LE(l.ofs);
        l.size = io::swap32LE(l.size);
        dir.lump_map.emplace(name, i);
    }

    return dir;
}

static std::string_view getName(WadLump& l) {
    // The lump name may or may not contain a nul
    // character, thus we need to compute the name
    // length in order to create a valid string_view.
    size_t len = 0;
    for (; len < sizeof(l.name); len++) {
        if (l.name[len] == 0) {
            break;
        }
    }
    return std::string_view{l.name, len};
}
