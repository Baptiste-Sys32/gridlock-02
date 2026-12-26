// ============================================================================
//  PARIS: SHOPS AND THEIR SIGNS
//     What is sold where, what is written over the door. All names are made up.
// ============================================================================
struct ShopTrade {
  int share, inside, blade;  // how common it is; what M_SHOPWIN shows behind the pane (trade + 14 * variant); what hangs out over the pavement, see ParisSigns::blade
  std::vector<const char *> names;
  static const std::vector<ShopTrade> &all() {
    static const std::vector<ShopTrade> T = {
        {13, 2 + 14 * 3, 0, {"CAFE DU COIN", "CAFE MISTRAL", "L'ESCALE  CAFE", "AU ROI DE COEUR  CAFE", "CAFE DES ARTISANS", "LE BON ACCUEIL  CAFE", "CAFE DES TILLEULS", "LE NARVAL  CAFE BAR"}},
        {4, 2 + 14 * 3, 2, {"CAFE TOBACCO  L'ANCRE", "CAFE TOBACCO  LE BRETON", "TOBACCO  DU MARCHE"}},
        {14, 2 + 14 * 1, 0, {"CHEZ LUCETTE", "LA BONNE FOURCHETTE", "AU COQ BAVARD", "LE CHAUDRON", "LA TABLE D'EMILE", "BISTRO DES HALLES", "BRASSERIE BELLEVUE", "CHEZ GASTON", "TRATTORIA DA ENZO", "LE MEKONG", "LOTUS D'OR", "LA MEDINA"}},
        {5, 8, 0, {"KEBAB  LE BOSPHORE", "CREPES  CHEZ YANN", "SANDWICHES  LA MIE", "PIZZA  VESUVIO"}},
        {7, 8, 0, {"BAKERY  DUVERNOY", "LE FOURNIL DE MARGOT", "BAKERY  AUX DEUX EPIS", "FOURNIL MIRABELLE", "BREAD & CAKES  LEROUX"}},
        {5, 0, 0, {"GROCERY  CHEZ SAMIR", "GROCERY  DES QUATRE VENTS", "FRUIT & VEG  LA BELLE SAISON", "MINI MARKET  LUTECE"}},
        {4, 4, 0, {"BUTCHER  GAUTHIER", "CHEESE  LA FERME DU COIN", "WINES  LA GRAPPE D'OR", "FISH  LA CRIEE BLEUE"}},
        {4, 10, 1, {"PHARMACY", "PHARMACY  MOREL", "PHARMACY  DU MARCHE"}},
        {13, 4 + 14 * 1, 0, {"MODE ADELE", "LILI PRINTEMPS", "ATELIER NOEMIE", "CHEMISES HECTOR", "LA PENDERIE", "ROSE & NOIR", "SHOES  AU PIED LEGER", "SHOES  MARTINGALE"}},
        {8, 12, 0, {"HAIR  CHEZ SYLVIE", "BARBER  MAURICE", "HAIR  CISEAUX D'ARGENT", "HAIR & BEAUTY  IRIS"}},
        {5, 6, 0, {"CREDIT DE LUTECE", "BANQUE SAINT-ELOI", "INSURANCE  LA PRUDENCE"}},
        {5, 9, 0, {"FLATS & HOUSES  AGENCE DU PARC", "FLATS & HOUSES  CLEF DE VOUTE", "TRAVEL  ESCALES LOINTAINES"}},
        {4, 11 + 14 * 2, 0, {"GALERIE ORSINI", "ANTIQUES  LE GRENIER", "FRAMES  AU CADRE D'OR", "GALERIE BLEU NUIT"}},
        {3, 11, 0, {"BOOKS  LA PAGE BLANCHE", "BOOKS  LE MARQUE-PAGE", "PAPERS & PRESS  DU COIN"}},
        {3, 10 + 14 * 2, 0, {"OPTICIAN  CLAIRVUE", "OPTICIAN  REGARD NEUF", "CLOCKS  L'HEURE JUSTE"}},
        {3, 11, 0, {"HARDWARE  TOUT UTILE", "KEYS & HEELS", "PAINTS  L'ARC-EN-CIEL", "BICYCLES  LA PETITE REINE"}},
        {2, 10, 0, {"FLOWERS  ROSALIE", "FLOWERS  AU LILAS BLANC"}},
        {2, 7, 0, {"LAUNDRY  BLEU BLANC", "DRY CLEANING  PLI PARFAIT"}},
        {2, 1, 0, {"RECORDS  VINYLE BLEU", "VIDEO  LA DERNIERE SEANCE"}},
        {2, 3, 0, {"INTERNET CAFE  CYBER 11", "PHONE & FAX  ALLO MONDE"}},
        {1, 4 + 14 * 2, 0, {"TOYS  LE LAPIN BLEU", "TOYS  PETIT TAMBOUR"}},
        {4, 13, 0, {"HOTEL DU PARC", "HOTEL BEAU SOLEIL", "HOTEL MODERNE", "HOTEL DE L'HORLOGE", "HOTEL DES TROIS ROIS"}},
    };
    return T;
  }
  static const ShopTrade &of(int k) { return all()[k]; }
  static int pick(Rng &r) {
    int sum = 0, k = 0;
    for (auto &t : all()) sum += t.share;
    for (int f = r.i(sum); k < (int)all().size() - 1 && (f -= all()[k].share) >= 0;) k++;
    return k;
  }
};
struct ParisSigns {
  static const int NUMBERS = 90;
  inline static std::vector<std::vector<vec4>> shop;  // per trade
  inline static vec4 number[NUMBERS], police, hospital, urgent, cross, bay, funicular, halt, tomb[3], cellar;
  inline static std::vector<vec4> care;  // the name of each of City::wards()
  static void paint() {
    auto &A = gAtlas;
    Kit::paintStreet();
    static const char *const FACE[4] = {F_COPPER, F_HELV, F_FUTURA, F_ROCK};
    int i = 0;
    shop.clear();
    for (auto &t : ShopTrade::all()) {
      shop.emplace_back();
      for (const char *n : t.names) shop.back().push_back(A.add(504, 54, [&](Paint &q) { q.text(n, FACE[i * 7 % 4], i * 7 % 4 == 0 ? 42 : 38, 252, 27, 0xffffff, 492); })), i++;
    }
    for (int k = 0; k < NUMBERS; k++) {
      char s[8];
      snprintf(s, sizeof s, k % 9 == 4 ? "%d BIS" : "%d", k + 1);
      number[k] = A.add(72, 48, [&](Paint &q) { q.all(0x14663c), q.fill(0x1b3f94, 4, 4, 64, 40), q.text(s, F_HELV, k % 9 == 4 ? 20 : 34, 36, 24, 0xffffff, 58); });
    }
    hospital = A.add(420, 60, [&](Paint &q) { q.text("HOSPITAL", F_HELV, 66, 210, 30, 0xffffff, 412); });
    auto slab = [&](int w, int h, unsigned ground, unsigned ink, std::vector<std::pair<const char *, int>> rows) {  // words cut in stone and painted
      return A.add(w, h, [&](Paint &q) {
        q.all(ground), q.frame(ink, 6, 3);
        float y = h * .5f;
        for (auto &e : rows) y -= e.second * .62f;
        for (auto &e : rows) y += e.second * .62f, q.text(e.first, F_COPPER, e.second, w * .5f, y, ink, w - 40), y += e.second * .62f;
      });
    };
    halt = slab(512, 84, 0x1a1a1c, 0xe8e2d0, {{"HALT!  HERE BEGINS THE EMPIRE OF DEATH", 34}});
    tomb[0] = slab(300, 130, 0xb8ad96, 0x2a2622, {{"BONES FROM THE", 22}, {"OLD CEMETERY OF THE", 22}, {"HOLY INNOCENTS", 26}, {"LAID HERE IN 1786", 22}});
    tomb[1] = slab(300, 130, 0xb8ad96, 0x2a2622, {{"BONES FROM THE", 22}, {"CHURCHYARD OF", 22}, {"SAINT-NICOLAS", 26}, {"LAID HERE IN 1804", 22}});
    tomb[2] = slab(300, 130, 0xb8ad96, 0x2a2622, {{"WHAT YOU ARE,", 24}, {"WE WERE.", 28}, {"WHAT WE ARE,", 24}, {"YOU WILL BE.", 28}});
    cellar = A.add(300, 60, [&](Paint &q) { q.all(0x2c3a30), q.frame(0xd8c890, 4, 2), q.text("CATACOMBS", F_COPPER, 40, 150, 31, 0xe8dcb0, 280); });
    funicular = A.add(500, 60, [&](Paint &q) { q.text("MONTMARTRE FUNICULAR", F_HELV, 42, 250, 31, 0xffffff, 488); });
    bay = A.add(300, 52, [&](Paint &q) { q.text("AMBULANCE", F_HELV, 46, 150, 26, 0xffffff, 292); });
    urgent = A.add(300, 50, [&](Paint &q) { q.text("EMERGENCY", F_HELV, 42, 150, 25, 0xffffff, 290); });
    cross = A.add(150, 200, [&](Paint &q) {
      q.all(0x1c56b4), q.frame(0xffffff, 1, 4);
      q.fill(0xffffff, 56, 58, 38, 122), q.fill(0xffffff, 14, 100, 122, 38);
      q.text("HOSPITAL", F_HELV, 25, 75, 28, 0xffffff, 132);
    });
    care.clear();
    for (auto &w : City::wards()) care.push_back(w.law ? vec4{} : A.add(512, 52, [&](Paint &q) { q.text(w.name.c_str(), F_HELV, 40, 256, 26, 0xffffff, 500); }));
    police = A.add(200, 32, [&](Paint &q) { q.text("POLICE", F_HELV, 30, 100, 16, 0xffffff, 190); });
  }
  static void plate(MB &m, int k, vec3 p) {
    m.st = S(0xffffff, M_SIGN, .3f, .03f, 1);
    m.quadUV(p, p + vec3{.33f, 0, 0}, p + vec3{.33f, .22f, 0}, p + vec3{0, .22f, 0}, number[k]);
  }
  static void name(MB &m, int trade, Rng &r, vec3 c, float wide, float tall, bool pale) {
    static const unsigned LIGHT[4] = {0xe6c98a, 0xf2e6ca, 0xffffff, 0xe6c98a}, DARK[4] = {0x21483d, 0x702f36, 0x253849, 0x202224};
    const auto &v = shop[trade];
    const vec4 uv = v[r.i((int)v.size())];
    const float w = std::min(wide, tall * .86f * 504 / 54), h = w * 54 / 504 * .5f;
    m.st = S(pale ? DARK[r.i(4)] : LIGHT[r.i(4)], M_SIGN, .4f, .03f);
    m.quadUV(c + vec3{-w * .5f, -h, 0}, c + vec3{w * .5f, -h, 0}, c + vec3{w * .5f, h, 0}, c + vec3{-w * .5f, h, 0}, uv);
  }
  static void blade(MB &m, int kind, vec3 p) {  // p: on the wall, at its middle
    m.st = S(0x202224, M_METAL, .5f);
    m.bbox({p.x - .02f, p.y - .02f, 0}, {p.x + .02f, p.y + .02f, .34f}, 16);
    if (kind == 1) {  // the green cross of a pharmacy
      m.st = S(0x18d060, M_GLOW, .4f, .10f);
      m.bbox({p.x - .06f, p.y - .38f, .60f}, {p.x + .06f, p.y + .38f, .84f}), m.bbox({p.x - .06f, p.y - .12f, .34f}, {p.x + .06f, p.y + .12f, .60f}), m.bbox({p.x - .06f, p.y - .12f, .84f}, {p.x + .06f, p.y + .12f, 1.10f});
    } else {  // the red roll of a tobacconist, called a carrot
      m.st = S(0xd02018, M_GLOW, .4f, .05f);
      const vec3 c{p.x, p.y, .52f};
      m.cyl(c - vec3{0, .55f, 0}, c, .05f, .17f, 8, false), m.cyl(c, c + vec3{0, .55f, 0}, .17f, .05f, 8, false);
    }
  }
};
