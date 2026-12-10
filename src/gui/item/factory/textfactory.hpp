// SPDX-FileCopyrightText: 2025 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
#include "itemfactory.hpp"
#include "libglownotegui_export.h"

class LIBGLOWNOTEGUI_EXPORT TextFactory : public ItemFactory
{
public:
    TextFactory();
    ~TextFactory() override = default;
    [[nodiscard]] std::shared_ptr<Item> create() const override;
};
