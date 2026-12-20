/*
 *  This file is part of vobsub2srt.
 *
 *  Copyright (C) 2010-2016 Rüdiger Sonderfeld <ruediger@c-plusplus.de>
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "srt.h++"

#include <cerrno>
#include <climits>
#include <string>

namespace {
std::string pts2srt(unsigned pts) {
  unsigned ms = pts / 90;
  unsigned const h = ms / (3600 * 1000);
  ms -= h * 3600 * 1000;
  unsigned const m = ms / (60 * 1000);
  ms -= m * 60 * 1000;
  unsigned const s = ms / 1000;
  ms %= 1000;

  char buf[32];
  std::snprintf(buf, sizeof(buf), "%02u:%02u:%02u,%03u", h, m, s, ms);
  return std::string(buf);
}
}

int write_srt(FILE *output, std::vector<sub_text_t> const &subs) {
  int error = 0;
  for(size_t i = 0; i < subs.size(); ++i) {
    unsigned end_pts = subs[i].end_pts;
    if(end_pts == UINT_MAX && i + 1 < subs.size())
      end_pts = subs[i + 1].start_pts;

    errno = 0;
    if(std::fprintf(output, "%zu\n%s --> %s\n%s\n\n", i + 1,
                    pts2srt(subs[i].start_pts).c_str(),
                    pts2srt(end_pts).c_str(), subs[i].text) < 0) {
      error = errno ? errno : EIO;
      break;
    }
  }
  errno = 0;
  if(std::fclose(output) != 0 && !error)
    error = errno ? errno : EIO;
  return error;
}
