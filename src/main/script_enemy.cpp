#pragma implementation
#include "script_enemy.h"
#include "angle.h"
#include "caption.h"
#include "found_list.h"

extern s8 D_800CA388;   /* place the camera looks at */
extern Vec3 D_800CA38C;
extern StageEnemies D_800CD7BC[];
extern HumanInfo D_800CDA04[];
extern MotionSounds D_800CDAD0[];
extern ScriptEnemy* D_800D8938[ScriptEnemy::COUNT];
extern s8 D_800D89B8[ScriptEnemy::COUNT];

inline void AddHalf(u32 id, s16 n) {
    s32 val = D_800C5640->func_8001CCD4(id);

    val += n;
    D_800C5640->func_8001CD94(id, val);
}

inline ScriptEnemy** GetSlot(s32 no) { return &D_800D8938[no]; }
inline s8* GetState(s32 no) { return &D_800D89B8[no]; }

s32 func_8008A9A0(EnemyParam* param, Task* parent, s32 id, Vec3* pos) {
    s32 result = 0;
    StageEnemies* list = D_800CD7BC;

    while (1) {
        if (param->unk06[1] == list->stage) {
            break;
        }
        if (list->stage == -1) {
            goto end;
        }
        list++;
    }
    if (list->stage != -1) {
        StageEnemy* entry = &list->enemies[param->no];
        EnemyHead head;

        head.stat = entry->stat;

        param->stat = head.stat;

        HumanInfo* info = &D_800CDA04[param->GetWeapon()];

        ScriptEnemy::func_8008C338(param->no);
        if (entry->spawn.slot != -1) {
            new ScriptEnemy(&entry->info, &entry->spawn, info, param, parent, id, pos, GetSlot(param->no),
            GetState(param->no));
        }
        result = 0;
    }
end:
    return result;
}

void ScriptEnemy::func_8008AB4C() {
    if (skin != NULL) {
        skin->flags |= 8;
    }
    skin = NULL;
    skin = new Skin((Task*)D_800C8004, 0, (Model*)lower->list.At(skinParts[0])->model, (Model*)lower->list.At(skinParts[1])->model,
    (Model*)lower->list.At(skinParts[2])->model, (ModelNode*)lower->list.At(skinParts[3])->node, skinData);
}

ScriptEnemy::ScriptEnemy(ScriptInfo* newScript, EnemySpawn* newSpawn, HumanInfo* newInfo, EnemyParam* newParam,
Task* parent, u32 id, Vec3* newPos, ScriptEnemy** newSlot, s8* newState)
    : Enemy(newSpawn, newInfo, newParam, parent, id) {
    script = newScript;
    s32 type = param->stat.type;
    oldMode = -1;
    unk2A4 = 0;
    step = 0;
    oldStep = 0;
    stepTime = 0;
    unk2B2 = -1;
    unk2A8 = 0;
    talkFlags = 0;
    slot = newSlot;
    state = newState;
    mode = type;
    motionList = newScript->motionList;
    listNo = -1;
    listTime = -1;
    far = newScript->far;
    near = newScript->near;
    skin = NULL;
    skinData = newScript->skin;
    skinParts = newScript->skinParts;
    if (skinData != NULL) {
        func_8008AB4C();
    }
    func_80056724(D_800CDAD0);
    if (newScript->sounds != NULL) {
        func_80056624(newScript->sounds);
    }
    PartModel* models = newScript->models;
    if (models != NULL && models->half != -1) {
        s32 i = 0;
        do {
            s32 half = models[i].half;
            s32 no = models[i].no;
            s32 model = models[i].model;
            if (model != 0) {
                ((HumanBodies*)this)->bodies[half]->list.SetModel(no, model);
            } else {
                ((HumanBodies*)this)->bodies[half]->list.At(no)->state |= 0x80;
            }
            i++;
            models = newScript->models;
        } while (models[i].half != -1);
    }
    if (newPos != NULL) {
        pos.x = newPos->x;
        pos.y = newPos->y;
        pos.z = newPos->z;
    }
    isDead = 1;
    for (s32 i = 0; 1; i++) {
        BoneList* list = &upper->list;

        if (i >= list->GetCount()) {
            break;
        }
        s32 pri = newScript->pri;

        list->At(i)->priOffset = pri;
        list->func_80052B18();
    }
    for (s32 i = 0; 1; i++) {
        BoneList* list = &lower->list;

        if (i >= list->GetCount()) {
            break;
        }
        s32 pri = newScript->pri;

        list->At(i)->priOffset = pri;
        list->func_80052B18();
    }
    if (param->GetWeapon() == 1) {
        AddHalf(0x868, 1);
    }
}

void ScriptEnemy::func_8008AF88() {
    if (motionList == NULL) {
        if (motion != 0) {
            func_8005423C(0, -1);
        }
    } else if (func_80056DB8(1) || listTime == -1) {
        listTime++;
        if (listNo == -1 || listTime >= motionList[listNo].time * 30) {
            listNo++;
            listTime = 0;
            while (1) {
                MotionStep* next = (MotionStep*)(listNo * 2 + (s32)motionList);
                if (next->motion == 0x70) {
                    listNo = next->time;
                    continue;
                }
                if (motion != next->motion) {
                    func_8005423C(next->motion, -1);
                }
                break;
            }
        }
    }
}

inline void CopyPos(Vec3* to, const Vec3* from) {
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

s32 ScriptEnemy::func_8008B098(s32 no, Command* cmd) {
    s32 next = no;
    s32 lastStep = step;
    BoxCollider* body = &collider;
    s32 mask; /* kinds of colliders */
    Vec3 center;
    FoundList list;

    body->AddFlags(8);
    switch (step) {
    case 0:
        unk2A8 = 0;
        step = 1;
        stepTime = 0;
    case 1:
        if (stepTime == 0 || no != 9) {
            cmd->no = 10;
            cmd->state = 0;
            next = 9;
            unk2B2 = D_800CA2E4->unk260->sector;
            break;
        }
        switch (cmd->state) {
        case 0: {
                if (D_800CA2E4->unk260->sector != unk2B2) {
                    next = 0;
                    cmd->state = 0;
                    break;
                }
                mask = 0x10;
                CopyPos(&center, &pos);
                Move(&center, rot.vy, 200);
                BoxCollider* c = &collider;

                if (func_80076228(D_800CB61C, c->unk1A, &center, rot.vy, 200, 0x1000, c, &list, mask, -1, 0)) {
                    step = 2;
                }
                if (distance < far) {
                    step = 2;
                }
                if (c->unk1A != D_800CA2E4->unk260->collider.unk1A) {
                    moveMode = 0;
                    func_8005423C(0, -1);
                    next = 0;
                    step = 3;
                }
                break;
            }
        case 1:
        case 2:
            step = 2;
            break;
        case -2:
        case -1:
        case 3:
        default:
            moveMode = 0;
            func_8005423C(0, -1);
            next = 0;
            step = 3;
            break;
        }
        break;
    case 2:
        if (stepTime == 0) {
            next = 12;
            cmd->no = 0;
            func_8005423C(0, -1);
        }
        if (stepTime > near && (stepTime & 3) == 0 && sightDistance == -1) {
            mask = 0x10;
            CopyPos(&center, &pos);
            Move(&center, rot.vy, 200);
            BoxCollider* c = &collider;

            if (!func_80076228(D_800CB61C, c->unk1A, &center, rot.vy, 200, 0x1000, c, &list, mask, -1, 0)) {
                step = 1;
            }
        }
        break;
    case 3:
        if (D_800CA2E4->unk260->collider.unk1A == body->unk1A) {
            step = 2;
        }
        break;
    }

    BoxCollider* c = &collider;

    if (c->IsUsed()) {
        if (*slot != NULL) {
            StopPlayer();
            StartTalk(ePatrol, 2, 2, 0);
        }
        c->ClearUsed();
    }
    if (step != lastStep) {
        stepTime = 0;
    } else {
        stepTime++;
    }
    return next;
}

s32 ScriptEnemy::func_8008B730(s32 no, Command* cmd) {
    s32 next = no;
    s32 lastStep = step;

    switch (lastStep) {
    case 0:
        switch (next) {
        case 12:
            if (distance >= 0x640) {
                break;
            }
        case 0:
            moveMode = 1;
            cmd->no = 1;
            next = 9;
            cmd->SetData(spawn.data);
            break;
        case 9:
            if (IsAtEnd()) {
                step = 10;
            } else if (cmd->state == 2 || distance > far) {
                next = 12;
                moveMode = 0;
                cmd->no = 0;
                func_8005423C(0, -1);
                cmd->state = 0;
            }
            break;
        }
        break;
    case 10:
        next = 6;
        break;
    }
    if (step != lastStep || next != no) {
        stepTime = 0;
    } else {
        stepTime++;
    }
    return next;
}

s32 ScriptEnemy::func_8008B8A4(s32 no, Command* cmd) {
    s32 next = no;
    s32 lastStep = step;

    switch (lastStep) {
    case 0:
        switch (no) {
        case 0:
            DebugPrint(1, "EmWait\n");
            moveMode = 1;
            cmd->no = 1;
            next = 9;
            cmd->SetData(spawn.data);
            break;
        case 12:
            DebugPrint(1, "EmTurn\n");
            if (distance < 0xC80) {
                step = 30;
            }
            break;
        case 9:
            DebugPrint(1, "EmMove %d %d %d\n", IsAtEnd(), cmd->state, distance);
            if (IsAtEnd()) {
                step = 10;
            } else if (cmd->state == 2) {
                next = 12;
                moveMode = 0;
                cmd->no = 0;
                func_8005423C(0, -1);
                cmd->state = 0;
            } else if (distance > far) {
                next = 12;
                oldAngle = rot.vy;
                moveMode = 0;
                cmd->no = 0;
                func_8005423C(0, -1);
                cmd->state = 0;
            }
            break;
        }
        break;
    case 10:
        moveMode = 0;
        next = 12;
        SetTurn(1, func_80093490(rot.vy, spawn.data[2]));
        param->stat.unk00[2] = spawn.data[2];
        func_8005423C(0, -1);
        step = 11;
        break;
    case 11:
        if (stepTime == 30) {
            step = 0;
            stepTime = 0;
            mode = eWait;
        }
        break;
    case 30:
        moveMode = 0;
        next = 12;
        SetTurn(1, func_80093490(rot.vy, oldAngle));
        func_8005423C(1, -1);
        step = 31;
        break;
    case 31:
        if (stepTime == 30) {
            moveMode = 1;
            cmd->no = 1;
            next = 9;
            cmd->SetData(spawn.data);
            step = 0;
            stepTime = 0;
        }
        break;
    }
    if (collider.IsUsed()) {
        s32 talkStep = step;

        if (talkStep == 11 && *slot != NULL) {
            StopPlayer();
            StartTalk(eTurn, talkStep, 0, 0);
        }
        collider.ClearUsed();
    }
    if (step != lastStep || next != no) {
        stepTime = 0;
    } else {
        stepTime++;
    }
    return next;
}

s32 ScriptEnemy::func_8008BC24(s32 no, Command* cmd) {
    s32 next = no;
    s32 lastStep = step;

    switch (lastStep) {
    case 0:
        if (talkFlags & 1) {
            step = 12;
            break;
        }
        step = 10;
    case 10:
        next = 12;
        cmd->no = 0;
        if (abs(func_800A8598(playerTurn)) > 0x200) {
            func_8005423C(1, -1);
        } else {
            func_8005423C(0, -1);
        }
        step = 11;
        break;
    case 11:
        if (cmd->state == 1) {
            step = 12;
        }
        break;
    case 12:
        if (*slot != NULL) {
            D_800CA2E4->func_80065A54(*slot, state);
            func_8005423C(script->talkMotion, -1);
            step = 13;
        } else {
            D_800CA2E4->unk260->unk1D4 &= ~0x100;
            step = 15;
        }
        break;
    case 13: {
            s32 isEnd = 0;

            if (func_80056DB8(1) || motion == 0) {
                isEnd = 1;
            }
            if (isEnd) {
                next = 0;
                step = 14;
                func_8005423C(oldMotion, -1);
            }
            break;
        }
    case 14:
        if (D_800C74CC == D_800C74D0) {
            step = 15;
        }
        break;
    case 15:
        if (talkFlags & 2) {
            step = oldStep;
            mode = oldMode;
            break;
        }
        step = 16;
    case 16:
        if (distance > 800) {
            step = 17;
        }
        break;
    case 17:
        cmd->no = 1;
        next = 12;
        cmd->unk02 = func_80093490(rot.vy, param->stat.unk00[2]);
        func_8005423C(1, -1);
        step = 18;
        break;
    case 18:
        if (cmd->state == 1) {
            step = oldStep;
            mode = oldMode;
            func_8005423C(oldMotion, -1);
        }
        break;
    }
    if (step >= 13) {
        BoxCollider* c = &collider;

        if (c->IsUsed()) {
            if (D_800C74CC == D_800C74D0) {
                StopPlayer();
                step = 0;
            }
            c->ClearUsed();
        }
    }
    if (step != lastStep || next != no) {
        stepTime = 0;
    } else {
        stepTime++;
    }
    return next;
}

s32 ScriptEnemy::Think(s32 no, Command* cmd) {
    s32 result = no;
    s32 next;
    s32 lastStep;
    BoxCollider* c;

    switch (mode) {
    case eWait:
        lastStep = step;
        next = no;
        if (lastStep == 0) {
            next = 0;
            cmd->no = 0;
            func_8008AF88();
        }
        if (step != lastStep) {
            stepTime = 0;
        } else {
            stepTime++;
        }
        c = &collider;
        if (c->IsUsed()) {
            if (*slot != NULL) {
                StopPlayer();
                StartTalk(eWait, 0, 0, 0);
            }
            c->ClearUsed();
        }
        result = next;
        break;
    case ePatrol:
        result = func_8008B098(no, cmd);
        break;
    case eMotion:
        next = no;
        if (step == 0) {
            next = 0;
            cmd->no = 0;
            func_8005423C(spawn.param, -1);
            step = 1;
        }
        c = &collider;
        if (c->IsUsed()) {
            if (*slot != NULL) {
                StopPlayer();
                StartTalk(eMotion, 0, 3, motion);
            }
            c->ClearUsed();
        }
        result = next;
        break;
    case eGuard:
        result = func_8008B730(no, cmd);
        break;
    case eTurn:
        result = func_8008B8A4(no, cmd);
        break;
    case eTalk:
        result = func_8008BC24(no, cmd);
        break;
    }
    if (script->isWatched) {
        s32 area = collider.unk1A;

        D_800CA388 = area;
        D_800CA38C = pos;
        D_800CA38C.y -= 480;
    }
    return result;
}
/* Not matching yet (tools/nonmatching.py) */
extern "C" {
INCLUDE_ASM("../asm/main/nonmatchings/main/script_enemy", Think__11ScriptEnemyiP7Command);
}

s32 ScriptEnemy::func_800567F4() {
    if (skin != NULL) {
        s32 pri = view->pri;
        s32 p = pri;
        if (pri >= 0) {
            if (!((skin->flags >> 1) & 1)) {
                skin->flags |= 2;
            }
            skin->pri = p;
        } else if ((skin->flags >> 1) & 1) {
            skin->flags &= ~2;
        }
    }
    return 0;
}

ScriptEnemy::~ScriptEnemy() {
    if (skin != NULL) {
        skin->flags |= 2;
        skin->flags |= 8;
    }
    if (param->GetWeapon() == 1) {
        AddHalf(0x868, -1);
    }
}

void ScriptEnemy::func_8008C338(s32 no) { D_800D89B8[no] = -1; }

s32 ScriptEnemy::func_8008C350(s32 no) { return D_800D89B8[no]; }

void ScriptEnemy::func_8008C368(s32 no, ScriptEnemy* enemy) { D_800D8938[no] = enemy; }

void ScriptEnemy::func_8008C380() {
    for (s32 i = 0; i < COUNT; i++) {
        D_800D8938[i] = NULL;
        D_800D89B8[i] = 0;
    }
    D_800C5640->func_8001CD94(0x870, 0);
    D_800C5640->func_8001CD94(0x868, 0);
    D_800C5640->func_8001CD94(0x86A, 0);
    D_800C5640->func_8001CD94(0x86C, 0);
    D_800C5640->func_8001CD94(0x86E, 0);
}

