/*******************************************************************************
 * texturepack_extension - TextureManager
 * Copyright (C) 2026 eternalfuture-e38299
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 *
 * Author: eternalfuture-e38299
 * GitHub: https://github.com/eternalfuture-e38299
 * Created: 2026/7/28
 *******************************************************************************/

#pragma once

#include <cstdint>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

#include "tefkernel-cpp-wrapper/patchlib/field.hpp"

struct DecodedTexture {
    std::vector<uint8_t> pixels;
    int width = 0;
    int height = 0;
};

class TextureManager final {
public:
    static TextureManager &Instance();

    TextureManager(const TextureManager &) = delete;
    TextureManager &operator=(const TextureManager &) = delete;

    /**
     * @brief 16 线程并行解码全部纹理（阻塞，直到全部完成）
     */
    void LoadAllBlocking();

    void *Get(const std::string &assetName,
              void (*configure)(const std::string &, patch_handle_t));

    [[nodiscard]] size_t Count() const;

    [[nodiscard]] std::string GetStats() const;

    void Clear();

private:
    TextureManager() = default;
    ~TextureManager() = default;

    std::unordered_map<std::string, DecodedTexture> _decoded;
    struct CachedTexture {
        patch_handle_t texture;
        void *root;
    };
    std::unordered_map<std::string, CachedTexture> _textures;
    mutable std::mutex _texMutex;
};
