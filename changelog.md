# DeathScreenTweaks Changelog
## v1.8.11 and v1.8.12
- 2.2091 as a game update was a net negative.
## v1.8.10
- Try to reduce framedrops from calculating progress until the next demon key.
## v1.8.9
- Aggressive trimming to minimize arbitrary CRLF snafus.
## v1.8.8
- Ugh fine, I'll use Fields.
## v1.8.6 and v1.8.7
- Basic housekeeping and refactoring.
## v1.8.5
- Added  `No Hyphens`  and  `Sisyphus: Practice Mode`  settings.
## v1.8.3 and v1.8.4
- Port to GD 2.2081.
## v1.8.2
- Update SNL quote bank.
- Fix some rare crash.
## v1.8.1
- Use sprites for the coins shown in `Show Collected Coins`.
  - To restore past behavior, toggle `Use ASCII Art for Coins Instead`.
- Added titles to the settings.
  - Wow, this mod grew a LOT!
- Added conditions for editing each setting.
  - Hello, Jasmine! This one's for you.
- Fix a rather mission-critical bug related to finding/locating the "New Best!" node.
## v1.8.0
- Added iOS JIT-less support.
- Added `Customize Position` and `Customize Rotation`.
  - Quite frankly, this shouldn't exist in the first place, but it's here purely for the sake of supporting it. :P
  - (Claude Sonnet 4 really needs to do a better job with leaving anchor points alone for nodes that won't even respond to anchor points...)
  - All default options are NOT exactly as seen in vanilla GD. If you would not like to edit positions or rotations, leave them disabled.
- Added `Customize Scale Animation`.
  - Change most of the traits of the scaling "New Best!" animation.
  - Options include editing the backdrop opacity, animation durations, and easing durations. Check the mod settings for more!
  - All default options are exactly as seen in vanilla GD.
- Added `Auto-Screenshot on Death`.
  - Requires PRNTSCRN to use.
  - Check the additional `Auto-Screenshot on Death, But...` setting to fine-tune UI visibility in your screenshots.
- Added `Show Collected Coins`.
  - The color of the text depends on the type of coins you're collecting.
  - This is currently ASCII art right now. Maybe there'll be a toggle to show the coin sprites instead. We'll see.
- Hopefully fixed `Sisyphus Audio` not stopping when the player respawns.
  - To restore original behavior, disable `Sisyphus: Stop SFX on Respawn`.
## v1.7.2
- Fix a bug introduced in v1.7.0 where fake "New Best" messages would spawn in twice on two-player levels. Sorry about that!
## v1.7.1
- Fixed compatability issues with JFP by changing function hooks.
## v1.7.0
- Added `Sisyphus`.
  - Requires dying at similar percentages of a level to qualify.
  - Comes with numerous options from including a custom image, changing the SFX, adjusting thresholds, and changing custom image scaling options.
- Added soft compatibility option when `Hide Rewards Animations` is enabled while <cl>Alphalaneous' Next Key When?</c> mod is installed.
  - Comes with additional "+1 Key!" indicator when receiving a new key while `Hide Rewards Animations` is enabled.
- Fix a big bug where the "New Best!" SFX was not playing at the correct times.
  - (Darn, how did I screw that one up?)
## v1.6.2
- Experimental iOS support.
## v1.6.1
- Refactor shuffling algorithms because that's apparently what people do in their free time, I guess.
## v1.6.0
- Added a "refresh quotes" button for convenience. No more full game restarts!
    - Toggling on/off quotes while the game is open will auto-reload quotes for the mod to choose from.
- Allow toggling on/off the default set of quotes.
- Added 50 quotes from SNL to celebrate SNL50.
    - "Live from New York, it's Saturday Night!"
- Fix some bugs here and there.
## v1.5.2
- Some cleanup from behind the scenes. Nothing noticeable for end users, though.
## v1.5.1
- Fix a stupid C++ crash for shuffling empty data types.
## v1.5.0
- Refactor source code into multiple files.
- Fix a bug where quotation marks weren't being replaced properly when using Oxygene One as the death screen font.
- Redo Oxygene One font to more accurately represent what's seen in vanilla GD.
- Replace a song lyric from the default set with another.
## v1.4.3
- Port to 2.2074.
## v1.4.2
- Fix a bug where disabling "Custom "New Best" Texts" would also disable font settings for "New Best" texts.
- Add Oxygene One font support (suggested by [Saritahh](https://discord.com/users/305158690204286979)).
- Increase minimum requirements for using DeathScreenTweaks.
## v1.4.1
- Added "Custom Quotes Only" option, by popular demand. (If no custom quotes are found, the mod will fall back to anything enabled from the default set of quotes.)
## v1.4.0
- Added "Custom 'New Best' SFX" options. (suggested by [datacocat](https://discord.com/users/1216556628049133579))
- Added "Always New Best" options. (suggested by [datacocat](https://discord.com/users/1216556628049133579))
- Added "Accurate Death Percent" options.
- Rewrote a few things in the source code.
## v1.3.1
- Fix a crash from selecting Fonts 1 through 9 (even though they're all objectively ugly). Thanks again, hiimjustin000!
## v1.3.0
- Rebrand to DeathScreenTweaks for consistency with LoadingScreenTweaks and EndscreenTweaks.
- Automatic migration of custom death messages from DisturbingNewBests.
- Rewrote a few config descriptions.
- Added option to hide the New Best screen itself, because that was apparently an attempted mod submission on the old Geode mod index.
## v1.2.0
- Port to 2.206. Big thanks to CatXus, Aktimoose, ninXout, and hiimjustin000 for helping out with testing!
## v1.1.2
- Replaced a few quotes in the default set in light of recent events.
- Replaced a few quotes in the Brandon Rogers set, because some of them were incredibly unfunny.
- A small optimization.
- Increase minimum Geode version requirement to 2.0.0-beta26.
## v1.1.1
- A single line swap to properly enforce text alignment.
## v1.1.0
- Added linewrapping support. Thanks sofabeddd!
- Added option to hide rewards animation on death.
- Added "Max Scale" option.
- *Technically*, this is the initial release for the Geode index, but there have been several notable changes between v1.0.0 and v1.1.0 that it's best to release a new version now to make sure everyone updates to this version.
## v1.0.0
- Initial release (for GitHub).
