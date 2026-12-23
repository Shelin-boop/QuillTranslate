# RC1 translation sample

Ollama 0.40.25, local CPU inference in an 8 GiB environment with three available CPU threads. Each model saw 11 source pairs in both directions. The prompts mirror RC1. Each result is one observation. Some requests reused a warm model. This sample measures neither memory required alongside a writing session nor equivalence to a professional service.

The 4b model preserved who requested help and who arranged the repair. It still missed the aversion in case 22, used the wrong German case in 14 and left an English pronoun in 32. The 2b model reversed the request for help and invented content in 43. Use the outputs below for review rather than relying on an aggregate score.

- qwen3.5:4b · Q4_K_M · 3.32 GB download · 4.38 s median · digest `d8b0f5e9760cd1682034f292d7ef72ec46f432149be0df7574bf2d6e92e38c04`
- qwen3.5:2b · Q8_0 · 2.68 GB download · 2.69 s median · digest `0689d44085e06d165161a8a9a1731344278cfb5aade63a3c3dbdb48ab54b130a`

|Case|Source|Reference|2b|4b|
|---|---|---|---|---|
|2|Ich bin gleich zurück.|I'll be right back.|I'm back in a minute.|I'll be right back.|
|2|I'll be right back.|Ich bin gleich zurück.|Ich werde kurz zurückkommen.|Ich bin gleich wieder da.|
|7|Sie ließ den Wagen reparieren.|She had the car repaired.|She had the car repaired.|She had the car fixed.|
|7|She had the car repaired.|Sie ließ den Wagen reparieren.|Sie hatte das Auto repariert.|Sie ließ das Auto reparieren.|
|14|Den Mann, dem sie half, kannte ich nicht.|I didn't know the man she helped.|The man she knew, I didn't know him.|I didn't know the man she helped.|
|14|I didn't know the man she helped.|Den Mann, dem sie half, kannte ich nicht.|Ich wusste nicht, dass der Mann geholfen hat.|Ich kannte den Mann nicht, den sie geholfen hat.|
|16|Jetzt sitzen wir in der Klemme.|Now we're in a tight spot.|Now we're stuck.|Now we're screwed.|
|16|Now we're in a tight spot.|Jetzt sitzen wir in der Klemme.|Jetzt sind wir in einer engsten Lage.|Jetzt sind wir in einer schwierigen Lage.|
|21|Sie konnte ihn nicht mehr sehen.|She could no longer see him.|She could no longer see him.|She could no longer see him.|
|21|She could no longer see him.|Sie konnte ihn nicht mehr sehen.|Sie konnte ihn nicht mehr sehen.|Sie konnte ihn nicht mehr sehen.|
|22|Sie konnte ihn nicht mehr sehen.|She couldn't stand the sight of him anymore.|She could no longer see him.|She couldn't see him anymore.|
|22|She couldn't stand the sight of him anymore.|Sie konnte ihn nicht mehr sehen.|Sie konnte ihn nicht mehr ansehen.|Sie konnte ihn nicht mehr ertragen.|
|29|Still. So unendlich still.|Quiet. So endlessly quiet.|So still. So infinitely still.|Still. So infinitely still.|
|29|Quiet. So endlessly quiet.|Still. So unendlich still.|Stille. Endlos stille.|Stille. So endlos still.|
|32|„Ich … ich weiß nicht.“|“I … I don't know.”|"I don't know..."|"I ... I don't know."|
|32|“I … I don't know.”|„Ich … ich weiß nicht.“|"...Ich weiß es nicht."|"I ... ich weiß es nicht."|
|36|Könnten Sie mir helfen?|Could you help me?|May I assist you?|Could you help me?|
|36|Could you help me?|Könnten Sie mir helfen?|Können Sie mir helfen?|Könnten Sie mir bitte helfen?|
|43|Er war sturzbetrunken.|He was absolutely wasted.|He was drunk on a napalm.|He was drunk as a bat.|
|43|He was absolutely wasted.|Er war sturzbetrunken.|Er war absolut vermischt.|Er war absolut betrunken.|
|47|Er muss nicht gehen.|He doesn't have to leave.|He doesn't have to go.|He doesn't have to go.|
|47|He doesn't have to leave.|Er muss nicht gehen.|Er muss nicht gehen.|Er muss nicht gehen.|
