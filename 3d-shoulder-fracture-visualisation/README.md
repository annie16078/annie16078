# BoneVoyage · Viewing a shoulder fracture in 3D

*Biomedical Engineering team project, King’s College London*

When two fragments of a broken bone touch, rotating the whole model still leaves the surfaces between them hidden. In BoneVoyage you can select just one fragment and move it aside.

Our team built BoneVoyage to explore how an orthopaedic surgeon might examine a proximal humerus fracture before surgery. We used one patient’s CT scan to build the prototype.

[View the project poster (PDF)](./BoneVoyage-Poster.pdf)

## What you can do in the viewer

I built the controls in Unity. You can move a fragment away from its neighbour, turn the newly exposed face towards you and zoom in on the fracture surface. We connected the viewer to a Looking Glass display to show how the fragments sit at different depths without needing a headset.

## Getting the edges right

Keeping each fragment separate meant following its outline across CT slices. We segmented the scan in 3D Slicer and smoothed the surfaces in Blender, taking care to preserve the shape of the fracture faces.

At a few thin edges, the CT values fell below our segmentation threshold. Parts of the outline disappeared, so we traced them back in by hand. I’d want to see how often that correction is needed across different fracture patterns before relying on the same threshold for another scan.

---

<details>
<summary><strong>한국어로 읽기</strong></summary>

## BoneVoyage · 근위 상완골 골절을 입체적으로 살펴보는 뷰어

*King’s College London 의공학 팀 프로젝트*

두 골편이 맞닿아 있으면 아무리 모형을 돌려 봐도 그 사이가 보이지 않습니다. BoneVoyage에서는 골편 하나만 골라 옆으로 옮길 수 있습니다. 그러면 다른 골편에 가려져 있던 골절면이 드러납니다.

정형외과 의사가 수술 전에 어깨 골절 부위를 여러 각도에서 살펴볼 수 있도록, 팀원들과 근위 상완골 골절 환자 한 명의 CT 영상으로 시제품을 만들었습니다.

[프로젝트 포스터 보기 (PDF)](./BoneVoyage-Poster.pdf)

### 골편 하나를 움직여 보면

제가 맡은 부분은 Unity에서 골편을 움직이고 화면을 확대하거나 축소하는 기능이었습니다. 옆으로 꺼낸 골편을 돌려 골절면이 정면을 향하게 한 뒤, 살펴보고 싶은 부분을 확대할 수 있습니다. 헤드셋 없이도 어느 골편이 더 앞에 있는지 구별할 수 있게 Looking Glass 디스플레이에 연결했습니다.

### CT에서 골편의 윤곽이 끊긴 곳

골편 하나가 여러 장의 CT 단면에 걸쳐 보입니다. 팀원들과 3D Slicer로 단면마다 골편을 구분하고 Blender에서 골절면의 모양을 최대한 유지하며 표면을 다듬었습니다.

까다로웠던 곳은 뼈가 얇아지는 가장자리였습니다. 일부는 CT값이 골편을 구분하는 기준보다 낮아서 윤곽이 중간에 끊겼고, 그 부분은 손으로 다시 그려 넣었습니다. 같은 기준을 다른 환자의 영상에도 쓸 수 있을지 판단하려면 골절 양상이 달라질 때 이런 보정이 얼마나 필요한지 더 살펴봐야 합니다.

</details>
