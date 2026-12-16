#ifndef SDK_TUI_UTILS_COLOR_H
#define SDK_TUI_UTILS_COLOR_H

#include <array>


namespace sdk::tui::utils
{


struct color_info 
{
  const char *name_;
  
  uint8_t index_256_;
  uint8_t index_16_;
  uint8_t red_;
  uint8_t green_;
  uint8_t blue_;
  uint8_t hue_;
  uint8_t saturation_;
  uint8_t value_;
};


  namespace impl
  {

  
  std::array<color_info, 256> palette256;


  } // namespace impl


struct color
{ 
  enum class color_type : uint8_t 
  {
    palette1, palette16, palette256, true_color
  };
  
  /// palette enum is the index of impl::palette256
  
  enum palette1  : uint8_t
  {
    default_value, /// transparent
  };

  enum palette16 : uint8_t
  {
    black = 0, red = 1, green = 2, yellow = 3, blue = 4, magenta = 5, cyan = 6, gray_light = 7, gray_dark = 8, 
    red_light = 9, green_light = 10, yellow_light = 11, blue_light = 12, magenta_light = 13, cyan_light = 14, white = 15
  };

  enum palette256: uint8_t
  {
    aquamarine_1 = 122, aquamarine_1_bis = 86, aquamarine_3 = 79, blue_1 = 21, blue_3 = 19, blue_3_bis = 20,
    blue_violet = 57, cadet_blue = 72, cadet_blue_bis = 73, chartreuse_1 = 118, chartreuse_2 = 112,
    chartreuse_2_bis = 82, chartreuse_3 = 70, chartreuse_3_bis = 76, chartreuse_4 = 64, cornflower_blue = 69,
    cornsilk_1 = 230, cyan_1 = 51, cyan_2 = 50, cyan_3 = 43, dark_blue = 18, dark_cyan = 36, dark_goldenrod = 136,
    dark_green = 22, dark_khaki = 143, dark_magenta = 90, dark_magenta_bis = 91, dark_olive_green_1 = 191,
    dark_olive_green_1_bis = 192, dark_olive_green_2 = 155, dark_olive_green_3 = 107, dark_olive_green_3_bis = 113,
    dark_olive_green_3_ter = 149, dark_orange = 208, dark_orange_3 = 130, dark_orange_3_bis = 166, dark_red = 52,
    dark_red_bis = 88, dark_sea_green = 108, dark_sea_green_1 = 158, dark_sea_green_1_bis = 193, dark_sea_green_2 = 151,
    dark_sea_green_2_bis = 157, dark_sea_green_3 = 115, dark_sea_green_3_bis = 150, dark_sea_green_4 = 65,
    dark_sea_green_4_bis = 71, dark_slate_gray_1 = 123, dark_slate_gray_2 = 87, dark_slate_gray_3 = 116,
    dark_turquoise = 44, dark_violet = 128, dark_violet_bis = 92, deep_pink_1 = 198, deep_pink_1_bis = 199,
    deep_pink_2 = 197, deep_pink_3 = 161, deep_pink_3_bis = 162, deep_pink_4 = 125, deep_pink_4_bis = 89,
    deep_pink_4_ter = 53, deep_sky_blue_1 = 39, deep_sky_blue_2 = 38, deep_sky_blue_3 = 31, deep_sky_blue_3_bis = 32,
    deep_sky_blue_4 = 23, deep_sky_blue_4_bis = 24, deep_sky_blue_4_ter = 25, dodger_blue_1 = 33, dodger_blue_2 = 27,
    dodger_blue_3 = 26, gold_1 = 220, gold_3 = 142, gold_3_bis = 178, green_1 = 46, green_3 = 34, green_3_bis = 40,
    green_4 = 28, green_yellow = 154, grey_0 = 16, grey_100 = 231, grey_11 = 234, grey_15 = 235, grey_19 = 236,
    grey_23 = 237, grey_27 = 238, grey_3 = 232, grey_30 = 239, grey_35 = 240, grey_37 = 59, grey_39 = 241,
    grey_42 = 242, grey_46 = 243, grey_50 = 244, grey_53 = 102, grey_54 = 245, grey_58 = 246, grey_62 = 247,
    grey_63 = 139, grey_66 = 248, grey_69 = 145, grey_7 = 233, grey_70 = 249, grey_74 = 250, grey_78 = 251,
    grey_82 = 252, grey_84 = 188, grey_85 = 253, grey_89 = 254, grey_93 = 255, honeydew_2 = 194, hot_pink = 205,
    hot_pink_2 = 169, hot_pink_3 = 132, hot_pink_3_bis = 168, hot_pink_bis = 206, indian_red = 131, indian_red_1 = 203,
    indian_red_1_bis = 204, indian_red_bis = 167, khaki_1 = 228, khaki_3 = 185, light_coral = 210,
    light_cyan_1_bis = 195, light_cyan_3 = 152, light_goldenrod_1 = 227, light_goldenrod_2 = 186,
    light_goldenrod_2_bis = 221, light_goldenrod_2_ter = 222, light_goldenrod_3 = 179, light_green = 119,
    light_green_bis = 120, light_pink_1 = 217, light_pink_3 = 174, light_pink_4 = 95, light_salmon_1 = 216,
    light_salmon_3 = 137, light_salmon_3_bis = 173, light_sea_green = 37, light_sky_blue_1 = 153,
    light_sky_blue_3 = 109, light_sky_blue_3_bis = 110, light_slate_blue = 105, light_slate_grey = 103,
    light_steel_blue = 147, light_steel_blue_1 = 189, light_steel_blue_3 = 146, light_yellow_3 = 187, magenta_1 = 201,
    magenta_2 = 165, magenta_2_bis = 200, magenta_3 = 127, magenta_3_bis = 163, magenta_3_ter = 164,
    medium_orchid = 134, medium_orchid_1 = 171, medium_orchid_1_bis = 207, medium_orchid_3 = 133, medium_purple = 104,
    medium_purple_1 = 141, medium_purple_2 = 135, medium_purple_2_bis = 140, medium_purple_3 = 97,
    medium_purple_3_bis = 98, medium_purple_4 = 60, medium_spring_green = 49, medium_turquoise = 80,
    medium_violet_red = 126, misty_rose_1 = 224, misty_rose_3 = 181, navajo_white_1 = 223, navajo_white_3 = 144,
    navy_blue = 17, orange_1 = 214, orange_3 = 172, orange_4 = 58, orange_4_bis = 94, orange_red_1 = 202, orchid = 170,
    orchid_1 = 213, orchid_2 = 212, pale_green_1 = 121, pale_green_1_bis = 156, pale_green_3 = 114,
    pale_green_3_bis = 77, pale_turquoise_1 = 159, pale_turquoise_4 = 66, pale_violet_red_1 = 211, pink_1 = 218,
    pink_3 = 175, plum_1 = 219, plum_2 = 183, plum_3 = 176, plum_4 = 96, purple = 129, purple_3 = 56, purple_4 = 54,
    purple_4_bis = 55, purple_bis = 93, red_1 = 196, red_3 = 124, red_3_bis = 160, rosy_brown = 138, royal_blue_1 = 63,
    salmon_1 = 209, sandy_brown = 215, sea_green_1 = 84, sea_green_1_bis = 85, sea_green_2 = 83, sea_green_3 = 78,
    sky_blue_1 = 117, sky_blue_2 = 111, sky_blue_3 = 74, slate_blue_1 = 99, slate_blue_3 = 61, slate_blue_3_bis = 62,
    spring_green_1 = 48, spring_green_2 = 42, spring_green_2_bis = 47, spring_green_3 = 35, spring_green_3_bis = 41,
    spring_green_4 = 29, steel_blue = 67, steel_blue_1 = 75, steel_blue_1_bis = 81, steel_blue_3 = 68, tan = 180,
    thistle_1 = 225, thistle_3 = 182, turquoise_2 = 45, turquoise_4 = 30, violet = 177, wheat_1 = 229, wheat_4 = 101,
    yellow_1 = 226, yellow_2 = 190, yellow_3 = 148, yellow_3_bis = 184, yellow_4 = 100, yellow_4_bis = 106,
  };

  color_type type_;
  
  uint8_t red_;
  uint8_t green_;
  uint8_t blue_;
  uint8_t alpha_;

  color();
  color(palette1 index);
  color(palette16 index);
  color(palette256 index);
  color(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha = 255);

  static color rgb(uint8_t red, uint8_t green, uint8_t blue);

  static color hsv(uint8_t hue, uint8_t saturation, uint8_t value);

  static color rgba(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha);
  
  static color hsva(uint8_t hue, uint8_t saturation, uint8_t value, uint8_t alpha);

  bool operator==(const color &other) const = default;
};


inline color_info get_color_info(color::palette16 index) { return impl::palette256[index]; }

inline color_info get_color_info(color::palette256 index) { return impl::palette256[index]; }


} // namespace sdk::tui::utils


#endif // #ifndef SDK_TUI_UTILS_COLOR_H