#pragma once

enum class FacingDirection {
    LEFT,
    RIGHT
};

enum class PlayerState {
    IDLE,
    RUNNING,
    JUMPING,
    DASHING,
    ATTACKING,
    HITSTUN,
    WALLSLIDING,
    BLOCKING,
    HEALING,
    CASTING
};

enum class AttackType {
    NONE,
    NORMAL,
    UP_SLASH,
    DOWN_SLASH
};
