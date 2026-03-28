Page({
    data: {
        temp:0,
        hum:0,
        light:0,
        mq135:0,
        tr:0,
        switch1:'关闭'
    },

   config: {
        authorization: "version=2018-10-31&res=products%2F5Vqn1Znhcr%2Fdevices%2Ftest&et=1923264000&method=md5&sign=9m7%2F7WpdU8UB0GrBOSExqQ%3D%3D",
        product_id: "5Vqn1Znhcr",
        device_name: "test",
        getinfo_url: 'https://iot-api.heclouds.com/thingmodel/query-device-property?product_id=5Vqn1Znhcr&device_name=test',
        setinfo_url: 'https://iot-api.heclouds.com/thingmodel/set-device-property' 
    },

    Onenet_GetInfo()
     {
        wx.request({
            url: this.config.getinfo_url,
            header:{
            'authorization':this.config.authorization
            },
            method:"GET",
            success: (e) =>
            {
                console.log(e);
                this.setData({
                mq135:e.data.data[2].value,
                hum:e.data.data[0].value,
                light:e.data.data[1].value,
                temp:e.data.data[4].value,
                tr:e.data.data[5].value
                })
            }
        })
    },

    Onenet_ctrl(event){
        const down = event.detail.value;//状态获取
        wx.showToast({
          title: '设置成功',
          icon: 'success' ,
          duration: 1000 ,
        }),
        wx.request({
          url: this.config.setinfo_url,
          header:{
              'authorization':this.config.authorization
          },
          method:"POST",
          data: {
              "product_id": this.config.product_id,
              "device_name": this.config.device_name,
              "params": {
              "switch1":down
              }
          },
        })
    },

    onLoad(){
        setInterval(this.Onenet_GetInfo,4000)
    },
})
