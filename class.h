#ifndef ANDROID_MOD_MENU_HOOK_H
#define ANDROID_MOD_MENU_HOOK_H



static int GetDamage(void *pthis)
{
    return ((int (*)(void *))getRealOffset(pAddress.GetDamage2))(pthis);
}
static void *GetWeaponOnHand(void *local) {
    void *(*GetWeaponOnHand)(void *local) = (void *(*)(void *))getRealOffset(pAddress.GetWeaponOnHand);
    return GetWeaponOnHand(local);
}
void SwapWeapon(void *Pthis,int32_t FANMJANBFIL,bool GDKLMFLNNGM)
{
    return ((void (*)(void *,int,bool,void*))getRealOffset(pAddress.swapweaopon2))(Pthis,FANMJANBFIL,GDKLMFLNNGM,nullptr);
}
void SwapWeapon1(void *Pthis,int32_t FANMJANBFIL,bool GDKLMFLNNGM)
{
    return ((void (*)(void *,int,bool,void*))getRealOffset(pAddress.swapweapon))(Pthis,FANMJANBFIL,GDKLMFLNNGM,nullptr);
}
bool GameFacade_Send(uint32_t messageID,void *msg,uint8_t sendOption,bool cacheMsgAnyWay)
{
    return ((bool (*)(uint32_t,void *,uint8_t,bool))getRealOffset(pAddress.GameFacade_Send))(messageID,msg,sendOption,cacheMsgAnyWay);
}


void *GKHECDLGAJA(void *pthis, void* a1)
{
    return ((void* (*)(void *,void *))getRealOffset(pAddress.GKHECDLGAJA))(pthis,a1);
}



static Vector3 Transform_INTERNAL_GetPosition(void *player)
{
    Vector3 out = Vector3::Zero();
    void (*_Transform_INTERNAL_GetPosition)(void *transform, Vector3 * out) = (void (*)(void *, Vector3 *))getRealOffset(pAddress.Transform_INTERNAL_GetPosition);
    _Transform_INTERNAL_GetPosition(player, &out);
    return out;
}


static void *Component_get_transform(void *player)
{
    void *(*_Component_GetTransform)(void *nullo) = (void *(*)(void *))getRealOffset(pAddress.Component_GetTransform);
    return _Component_GetTransform(player);
}

static void *GetHeadTF(void* player) {
    void *(*_GetHeadTF)(void *_this) = (void *(*)(void *))getRealOffset(pAddress.HeadTF2);
    return _GetHeadTF(player);
}

Vector3 GetHeadPosition(void* player) {
    return Transform_INTERNAL_GetPosition(Component_get_transform(GetHeadTF(player)));
}

static void *get_main() {
    void *(*nget_main)(void *Instance) = (void *(*)(void *))getRealOffset(pAddress.Camera_main);
    return nget_main(nullptr);
}

Vector3 WorldToScreenPoint(Vector3 pos) {
    auto main = get_main();
    if (main) {
        auto Camera_WorldToScreenPoint = (Vector3 (*)(void *, Vector3))getRealOffset(pAddress.WorldToScreenPoint);
        return Camera_WorldToScreenPoint(main, pos);
    }
    return {0, 0, 0};
}

static Vector3 GetForward(void *player) {
    Vector3 (*NGetForward)(void *players) = (Vector3 (*)(void *))getRealOffset(pAddress.get_forward);
    return NGetForward(player);
}
static int GetHp(void *instance) {
    return ((int (*)(void *)) getRealOffset(pAddress.GetHp))(instance);
}

static void set_aim(void *player, Quaternion look) {
    void (*_set_aim)(void *player, Quaternion look) = (void (*)(void *, Quaternion))getRealOffset(pAddress.set_aim);
    _set_aim(player, look);
}

static bool get_IsSighting(void *player) {
    bool (*_get_IsSighting)(void *players) = (bool (*)(void *))getRealOffset(pAddress.get_IsSighting);
    return _get_IsSighting(player);
}

static bool IsFiringPlayer(void *player) {
    bool (*_IsFiringPlayer)(void *players) = (bool (*)(void *))getRealOffset(pAddress.get_IsFiringFromPRI);
    return _IsFiringPlayer(player);
}
static void Transform_set_position(void *player, Vector3 inn)
{
    void (*_Transform_SetPosition)(void *transform, Vector3 in) = (void (*)(void *, Vector3))getRealOffset(pAddress.Transform_SetPosition);
    _Transform_SetPosition(player, inn);
}
static Vector3 Transform_get_forward(void *player)
{
    Vector3 (*_GetForward)(void *players) = (Vector3(*)(void *))getRealOffset(pAddress.get_forward);
    return _GetForward(player);
}

static void SetResolution(int32_t width, int32_t height, int32_t fullscreenMode, int32_t preferredRefreshRate)
{
    void (*_SetResolution)(int32_t width, int32_t height, int32_t fullscreenMode, int32_t preferredRefreshRate) = (void (*)(int32_t,int32_t,int32_t,int32_t))getRealOffset(pAddress.SetResolution);
    return _SetResolution(width,height,fullscreenMode,preferredRefreshRate);
}

static bool get_isVisible(void *player) {
    bool (*Nget_isVisible)(void *players) = (bool (*)(void *))getRealOffset(pAddress.get_isVisible);
    return Nget_isVisible(player);
}

static bool IsLocalTeammate(void *instance) {
    return ((bool (*)(void *)) getRealOffset(pAddress.IsLocalTeammate))(instance);
}

static void *Camera_main() {
    void *(*_Camera_main)(void *nuls) = (void *(*)(void *))getRealOffset(pAddress.Camera_main);
    return _Camera_main(nullptr);
}

static Vector3 CameraPosition(void *player)
{
    return Transform_INTERNAL_GetPosition(Component_get_transform(get_main()));
}
void* TransformNode(void *_this)
{
    return ((void* (*)(void *))getRealOffset(pAddress.TransformNode))(_this);
}
int GetTypeWeapon(void * Weapon) {
    if (Weapon){
        int (*_GetTypeWeapon)(void *) = (int (*)(void *))(pAddress.TypeWeapon);
        return _GetTypeWeapon(Weapon);
    }
    return 0;
}

float get_time() {
    if (pAddress.get_time)
    {
        float (*_get_time)(void *Instance) =  (float (*)(void *))(pAddress.get_time);
        return _get_time(nullptr);
    }
    return 0;
}

static void *Current_Local_Player() {
    void *(*_Local_Player)(void *players) = (void *(*)(void *))getRealOffset(pAddress.Current_Local_Player);
    return _Local_Player(NULL);
}

static bool IsStreamerVisible(void *player) {
    bool (*_IsStreamerVisible)(void *players) = (bool (*)(void *))getRealOffset(pAddress.get_isVisibleMoita);
    return _IsStreamerVisible(player);
}
static void *IsDieing(void *player) {
    void *(*_IsDieing)(void *players) = (void *(*)(void *))getRealOffset(pAddress.get_IsDieing);
    return _IsDieing(player);
}
static int GetWeapon(void* enemy) {
    int (*GetWeapon)(void *player) = (int(*)(void *))getRealOffset(pAddress.GetWpid);
    return GetWeapon(enemy);
}
void *get_HeadCollider(void *pthis)
{
    return ((void* (*)(void *))getRealOffset(pAddress.get_HeadCollider))(pthis);
}
void *HeadColli(void* enemy)
{
    if (enemy == 0) return nullptr;

    void *collider = *(void **)((uintptr_t)enemy + 0x444);

    return collider;
}
void *get_gameObject(void *Pthis)
{
    return ((void* (*)(void *))getRealOffset(pAddress.get_gameObject))(Pthis);
}
static bool Physics_Raycast(Vector3 camLocation, Vector3 headLocation, unsigned int LayerID, void* collider) {
    bool (*_Physics_Raycast)(Vector3 camLocation, Vector3 headLocation, unsigned int LayerID, void* collider) = (bool(*)(Vector3, Vector3, unsigned int, void*))getRealOffset(pAddress.Raycast2);
    return _Physics_Raycast(camLocation, headLocation, LayerID, collider);
}


bool isVisible_Aimbot(void * player)
{
    void *hitObj = NULL;
    void *HeadTF = TransformNode(*(void **) ((uint64_t) player + pAddress.HeadTF));
    Vector3 EnemyHeadPosition = Transform_INTERNAL_GetPosition(HeadTF);
    Vector3 LocalPlayerPos = CameraPosition(Current_Local_Player());
    return !Physics_Raycast(LocalPlayerPos, EnemyHeadPosition,12, &hitObj);

}


static void *get_MyPhsXData(void *player) {
    void *(*_get_MyPhsXData)(void *component) = (void *(*)(void *))(0x15028AC);
    return _get_MyPhsXData(player);
}

static monoString *U3DStr(const char *str) {
    monoString *(*String_CreateString)(void *_this, const char *str) = (monoString * (*)(void *, const char *))getRealOffset(pAddress.CreateString);
    return String_CreateString(NULL, str);
}
static monoString *U3DStrFormat(float distance) {
    char buffer[128] = {0};
    sprintf(buffer, "[ %.f M NATION CHEATS]", distance);
    return U3DStr(buffer);
}
#endif