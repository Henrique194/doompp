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

#include "common/fs.h"
#include "common/host.h"
#include "file_wad.h"
#include <vector>
#include <utility>

static bool initialized = false;
static std::vector<WadFile> wads;

void FileSys::init() {
    if (initialized) {
        return;
    }
    FileSys::addWad("DOOM.WAD");
    initialized = true;
}

void FileSys::shutdown() {
    if (!initialized) {
        return;
    }
    wads.clear();
    wads.shrink_to_fit();
    initialized = false;
}

void FileSys::addWad(const char* filename) {
    auto wad = WadFile::open(filename);
    if (!wad) {
        PANIC("Could not open \'%s\': %s", filename, wad.error());
    }
    wads.push_back(std::move(*wad));
}
