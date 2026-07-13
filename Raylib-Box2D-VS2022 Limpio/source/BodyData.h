#pragma once

enum class BodyType
{
    None,
    Ground,
    Launcher,
    Projectile,
    Target
};

struct BodyData
{
    BodyType type;
    int id;

    BodyData()
    {
        type = BodyType::None;
        id = -1;
    }

    BodyData(BodyType bodyType, int objectId)
    {
        type = bodyType;
        id = objectId;
    }
};