# Paired body movement in Badia

We used [Harmony4D](https://huggingface.co/datasets/Jyun-Ting/Harmony4D), by Rawal Khirodkar and colleagues, for the new paired movement. See the [research paper](https://arxiv.org/abs/2410.20294), the [source archive](https://huggingface.co/datasets/Jyun-Ting/Harmony4D/tree/main/test) and the accompanying [MIT notice](LICENSE).

Both performers come from the same synchronized multiview recording. The authors estimate 3D pose without markers. We used the aria01 and aria02 arrays from the 17-point poses in 009_sword2 in 05_sword2.zip. We have no confirmation of professional stunt credentials. The data has no finger rotations or tracked sword points. Blade and grip solving, contact marks and the choreography outside the sampled intervals still depend on the game's other sources and authored motion.

The local archive slice starts at byte 409672365 and ends at 410990861 inclusive. Its SHA-256 is 059013812ec6f576e2b928ee27b7df011be6769386076cbfd3c5e4c0024a68fe. To reproduce from the public data, run python3 harmony/get.py and python3 harmony/bake.py with Python 3 and NumPy. The included exchange3d.h is sufficient to compile without downloading. The extractor reads numerical arrays without executing pickled code.

We filtered both actors with the same five-point binomial kernel. In chapter order the seven source windows have centers at frames 401, 260, 540, 458, 597, 819 and 76. Each uses 21 consecutive samples, with two more on either side for smoothing. We removed linear drift, projected the motion onto the approach axis, limited extreme displacements and retimed both tracks on a common clock. The center is an editorial choice, with no recorded contact annotation. At the opening bind the combat solver keeps the two edges together. At each planned step, the ankle spread and stride inform a world-space landing. A planted foot stays there until its next lift.

A shorter application of the same relative motion helps the captain and an available defending player prepare for a cut in real time. That layer fades out before release. Full player input, the attack clock, counter windows, scoring and the original soundtrack are retained.
