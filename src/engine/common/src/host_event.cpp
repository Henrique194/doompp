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

#include "common/host.h"
#include <SDL2/SDL.h>

static bool initialized = false;

// Maximum number of events that can be cached.
static constexpr u32 MAX_CACHED = 512;
// Circular buffer for cached events.
static Event cached[MAX_CACHED];
// Index of the next cached event to read.
static u32 head = 0;
// Index of the next position to cache event.
static u32 tail = 0;

static void cacheEvent(Event ev);
static Event getEvent();
static Event pollEvent();

void Host::initEvents() {
    if (initialized) {
        return;
    }
    if (SDL_InitSubSystem(SDL_INIT_TIMER)) {
        PANIC("Failed to initialize timer: %s", SDL_GetError());
    }
    if (SDL_InitSubSystem(SDL_INIT_EVENTS)) {
        PANIC("Failed to initialize events system: %s", SDL_GetError());
    }
    initialized = true;
}

void Host::shutdownEvents() {
    if (!initialized) {
        return;
    }
    SDL_QuitSubSystem(SDL_INIT_EVENTS);
    SDL_QuitSubSystem(SDL_INIT_TIMER);
    initialized = false;
}

u32 Host::pumpEvents() {
    if (!initialized) {
        return 0;
    }
    while (true) {
        Event ev = pollEvent();
        if (ev.type == EventType::None) {
            return ev.time;
        }
        cacheEvent(ev);
    }
}

void Host::eventLoop() {
    while (true) {
        Event ev = getEvent();
        switch (ev.type) {
            case EventType::None:
                return;
            case EventType::Quit:
                Host::quit();
                break;
        }
    }
}

static void cacheEvent(Event ev) {
    cached[tail++ % MAX_CACHED] = ev;
}

static Event getEvent() {
    if (head != tail) {
        return cached[head++ % MAX_CACHED];
    }
    return pollEvent();
}

static Event pollEvent() {
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        u32 ms = ev.common.timestamp;
        switch (ev.type) {
            default:
                // Ignore unknown events.
                break;
            case SDL_QUIT:
                return {EventType::Quit, ms};
        }
    }
    u32 ms = SDL_GetTicks();
    return {EventType::None, ms};
}
