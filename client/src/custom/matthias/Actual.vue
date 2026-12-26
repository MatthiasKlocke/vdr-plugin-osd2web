<template>
  <div id="Actual">
    <div v-if="replay_active">
      <o2w-replay v-if="replay" :replay="replay"></o2w-replay>
    </div>
    <div v-else="">
      <div class="channel flexrow mt-1">
        <div v-if="logoname" class="chlogo flexitem">
          <img class="chlogo" :src="'/data/channellogo?name=' + logoname + '&id=' + channel.channelid" />
        </div>
        <div class="chtxt flexitemgrow">
          <p>{{channel.channelname}}</p>
        </div>
        <div class="chnr flexitem">{{channel.channelnumber}}</div>
      </div>
      <div v-if="!radio">
        <div v-if="following">
          <o2w-event :event="present" :isPresent="true" :hasEpg="true"></o2w-event>
          <div class="eventsep"/>
          <o2w-event :event="following" :isPresent="false" :hasRadio="false" :hasEpg="true"></o2w-event>
        </div>
        <div v-else="">
          <o2w-event :event="present" :isPresent="true" :hasEpg="false"></o2w-event>
        </div>
        <div>
        	<o2w-timer class="timerarea" />
        </div>
      </div>
      <div v-else="">
        <div v-if="following">
          <o2w-event :event="present" :radio="radio" :channel="channel" :isPresent="true" :isRadio="true" :hasEpg="true"></o2w-event>
          <div class="eventsep"/>
          <o2w-event :event="following" :isPresent="false" :hasRadio="true" :hasEpg="true"></o2w-event>
        </div>
        <div v-else="">
          <o2w-event :event="present" :radio="radio" :channel="channel" :isPresent="true" :isRadio="true" :hasEpg="false"></o2w-event>
        </div>
      </div>
    </div>
  </div>
</template>

<script>
export default {
    name: 'o2wActual',
    data() {
        return {
            replay_active: null,
            channel: {},
            present: {},
            following: {},
            radio: {},
            replay: {}
        }
    },
    created() {
        this.$root.$on("actual", (data) => {
            this.channel = data.channel;
            this.present = data.present;
            this.following = data.following;
            this.radio = data.radio;
        });
        this.$root.$on("replay", (data) => {
            this.replay_active = data.active;

            if (!data.active) {
                this.replay = null;
                return;
            }

            // only recordings have a channel (not e.g. the mediaplayer)

            if (data.info && data.info.channelid) {
                this.channel.channelid = data.info.channelid;
                this.channel.channelname = data.info.channelname;
            }

            this.replay = data;
        });
    },
    computed: {
        logoname: function () {
            return this.$root.hasChannelLogos && this.channel.channelname ? encodeURIComponent(this.channel.channelname) : '';
        }
    }
}
</script>
